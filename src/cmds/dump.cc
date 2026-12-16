#include "dump.h"
#include "lib/instructions.h"
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <print>
#include <sys/types.h>
#include <vector>

namespace {
void dump_code(const std::vector<uint8_t> &buffer, size_t start) {
    int width = 0;
    for (auto len = buffer.size(); len > 0; (len /= 10, width++)) {
    }

    size_t i = 0;
    while (start + 4 * i + 3 < buffer.size()) {
        size_t idx = start + 4 * i;
        instr::Instruction instruction{
            (static_cast<uint32_t>(buffer[idx + 3]) << 24) |
            (static_cast<uint32_t>(buffer[idx + 2]) << 16) |
            (static_cast<uint32_t>(buffer[idx + 1]) << 8) |
            (static_cast<uint32_t>(buffer[idx + 0]))};

        auto res = instruction.validate();
        if (!res.has_value()) {
            std::println(stderr, "{:{}} {}", i, width, res.error());
            continue;
        }

        std::string s = instr::stringify(instruction);
        std::println("{:{}} {}", i, width, s);
        i += 1;
    }
}

int dump_pool(const std::vector<uint8_t> &buffer, size_t start, size_t len) {
    for (size_t i = 0; i < len; i++) {
        size_t idx = start + 8 * i;
        uint64_t data = 0;
        for (size_t j = 0; j < 8; j++) {
            data |= static_cast<uint64_t>(buffer[idx + j]) << (8 * j);
        }
        if (i != 0)
            std::print(" ");
        std::print("{:016x}", data);
    }
    if (len != 0)
        std::println("");

    return 0;
}
} // namespace

int dump(std::string filename) {
    std::ifstream file(filename, std::ios::binary);
    if (file.fail()) {
        std::println(stderr, "cannot open file {}", filename);
        return 1;
    }

    std::error_code ec;
    auto size = std::filesystem::file_size(filename, ec);
    if (ec) {
        std::println(stderr, "cannot stat {}: {}", filename, ec.message());
        return 1;
    }

    std::vector<uint8_t> buffer(size);
    if (!file.read(reinterpret_cast<char *>(buffer.data()),
                   static_cast<std::streamsize>(size))) {
        std::println(stderr, "failed to read {}", filename);
        return 1;
    }

    if (buffer.size() < 16) {
        std::println(stderr, "missing header");
        return 1;
    }

    size_t pool_size = 0;
    for (size_t i = 0; i < 8; i++) {
        pool_size |= static_cast<uint64_t>(buffer[i]) << (8 * i);
    }
    if (buffer.size() < pool_size + 8) {
        std::println(stderr, "pool incomplete");
        return 1;
    }

    std::println("pool size {}", pool_size);
    dump_pool(buffer, 8, pool_size);
    dump_code(buffer, 8 + 8 * pool_size);

    return 0;
}

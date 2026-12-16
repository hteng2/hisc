#include "compile.h"
#include "lib/binary.h"
#include "lib/instructions.h"
#include <cctype>
#include <charconv>
#include <cstdint>
#include <expected>
#include <fstream>
#include <ios>
#include <optional>
#include <print>
#include <string>
#include <string_view>
#include <system_error>
#include <vector>

namespace {

std::optional<std::vector<std::string_view>> split_line(std::string_view l) {
    if (l.empty())
        return std::vector<std::string_view>{};
    if (l.front() == ' ' || l.back() == ' ')
        return std::nullopt;
    for (char c : l) {
        if (c != ' ' && std::isspace(static_cast<unsigned char>(c)))
            return std::nullopt;
    }
    std::vector<std::string_view> tokens;
    size_t i = 0;
    while (true) {
        size_t j = l.find(' ', i);
        if (j == std::string_view::npos) {
            tokens.push_back(l.substr(i));
            break;
        }
        if (j == i)
            return std::nullopt;
        tokens.push_back(l.substr(i, j - i));
        i = j + 1;
    }
    return tokens;
}

std::optional<uint64_t> parse_dec(std::string_view s) {
    if (s.empty())
        return std::nullopt;
    uint64_t value = 0;
    auto [ptr, ec] = std::from_chars(s.data(), s.data() + s.size(), value);
    if (ec != std::errc{} || ptr != s.data() + s.size())
        return std::nullopt;
    return value;
}

std::optional<uint64_t> parse_quadword(std::string_view s) {
    if (s.starts_with("0x") || s.starts_with("0X"))
        s.remove_prefix(2);
    if (s.empty() || s.size() > 16)
        return std::nullopt;
    uint64_t value = 0;
    auto [ptr, ec] = std::from_chars(s.data(), s.data() + s.size(), value, 16);
    if (ec != std::errc{} || ptr != s.data() + s.size())
        return std::nullopt;
    return value;
}

} // namespace

std::expected<void, std::vector<std::string>>
compile(std::string in_filename, std::string out_filename) {
    std::vector<std::string> errors;

    std::ifstream in_file(in_filename);
    if (in_file.fail()) {
        errors.push_back(std::format("cannot open file {}", in_filename));
        return std::unexpected(errors);
    }

    std::string line;
    if (!std::getline(in_file, line)) {
        errors.push_back("expected 'pool size <n>'");
        return std::unexpected(errors);
    }

    std::string_view header = line;
    auto header_tokens = split_line(header);
    if (!header_tokens) {
        errors.push_back(std::format("invalid line: '{}'", header));
        return std::unexpected(errors);
    }
    if (header_tokens->size() != 3 || (*header_tokens)[0] != "pool" ||
        (*header_tokens)[1] != "size") {
        errors.push_back(
            std::format("expected 'pool size <n>', got '{}'", header));
        return std::unexpected(errors);
    }
    auto pool_size = parse_dec((*header_tokens)[2]);
    if (!pool_size) {
        errors.push_back(
            std::format("invalid pool size '{}'", (*header_tokens)[2]));
        return std::unexpected(errors);
    }

    std::println("pool size {}", *pool_size);

    std::vector<uint64_t> pool;
    while (pool.size() < *pool_size) {
        if (!std::getline(in_file, line)) {
            errors.push_back("pool incomplete");
            break;
        }
        auto tokens = split_line(line);
        if (!tokens) {
            errors.push_back(std::format("invalid line: '{}'", line));
            break;
        }
        for (std::string_view tok : *tokens) {
            if (pool.size() == *pool_size) {
                errors.push_back(
                    std::format("unexpected token '{}' after pool", tok));
                break;
            }
            auto quadword = parse_quadword(tok);
            if (!quadword) {
                errors.push_back(std::format("invalid quadword '{}'", tok));
                break;
            }
            pool.push_back(*quadword);
        }
        if (!errors.empty())
            break;
    }
    if (!errors.empty())
        return std::unexpected(errors);

    std::vector<instr::Instruction> instructions;
    while (std::getline(in_file, line)) {
        auto tokens = split_line(line);
        if (!tokens) {
            errors.push_back(std::format("invalid line: '{}'", line));
            continue;
        }
        if (tokens->empty())
            continue;
        auto res = instr::parse(line);
        if (!res) {
            errors.push_back(res.error());
            continue;
        }
        instructions.push_back(*res);
    }
    if (!errors.empty())
        return std::unexpected(errors);

    Binary binary{pool, instructions};

    std::vector<uint8_t> bytes;
    auto push_u64 = [&](uint64_t value) {
        for (size_t i = 0; i < 8; i++)
            bytes.push_back(static_cast<uint8_t>((value >> (8 * i)) & 0xFF));
    };
    auto push_u32 = [&](uint32_t value) {
        for (size_t i = 0; i < 4; i++)
            bytes.push_back(static_cast<uint8_t>((value >> (8 * i)) & 0xFF));
    };

    push_u64(binary.pool.size());
    for (uint64_t quadword : binary.pool)
        push_u64(quadword);
    for (const instr::Instruction &instruction : binary.instructions)
        push_u32(instruction.code);

    std::ofstream out_file(out_filename, std::ios::binary);
    if (out_file.fail()) {
        errors.push_back(std::format("cannot open file {}", out_filename));
        return std::unexpected(errors);
    }

    out_file.write(reinterpret_cast<const char *>(bytes.data()),
                   static_cast<std::streamsize>(bytes.size()));
    if (!out_file) {
        errors.push_back(std::format("failed to write file {}", out_filename));
        return std::unexpected(errors);
    }

    return {};
}

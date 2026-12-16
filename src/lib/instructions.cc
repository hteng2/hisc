#include "instructions.h"

#include <cctype>
#include <charconv>
#include <cstddef>
#include <cstdint>
#include <expected>
#include <format>
#include <optional>
#include <string>
#include <string_view>
#include <system_error>
#include <vector>

namespace {

bool is_reg(uint8_t reg) { return reg < 16; }

bool is_size(uint8_t size) {
    return size == 1 || size == 2 || size == 4 || size == 8;
}

bool is_optype1(uint8_t type) { return type < 16 && type != 12; }

bool is_optype2(uint8_t type) { return type < 8; }

std::string_view type_name(instr::InstructionType type) {
    switch (type) {
    case instr::InstructionType::Push:
        return "push";
    case instr::InstructionType::Pop:
        return "pop";
    case instr::InstructionType::Alloc:
        return "alloc";
    case instr::InstructionType::Free:
        return "free";
    case instr::InstructionType::Load:
        return "load";
    case instr::InstructionType::Store:
        return "store";
    case instr::InstructionType::Set:
        return "set";
    case instr::InstructionType::Write:
        return "write";
    case instr::InstructionType::Op1:
        return "op1";
    case instr::InstructionType::Op2:
        return "op2";
    case instr::InstructionType::If:
        return "if";
    case instr::InstructionType::Jmp:
        return "jmp";
    case instr::InstructionType::Print:
        return "print";
    case instr::InstructionType::Exit:
        return "exit";
    }
    return "unknown";
}

std::string_view reg_name(instr::Register reg) {
    switch (reg) {
    case instr::Register::Cz:
        return "cz";
    case instr::Register::Pc:
        return "pc";
    case instr::Register::R0:
        return "r0";
    case instr::Register::R1:
        return "r1";
    case instr::Register::R2:
        return "r2";
    case instr::Register::R3:
        return "r3";
    case instr::Register::R4:
        return "r4";
    case instr::Register::R5:
        return "r5";
    case instr::Register::R6:
        return "r6";
    case instr::Register::R7:
        return "r7";
    case instr::Register::R8:
        return "r8";
    case instr::Register::R9:
        return "r9";
    case instr::Register::Ra:
        return "ra";
    case instr::Register::Rb:
        return "rb";
    case instr::Register::Rc:
        return "rc";
    case instr::Register::Rd:
        return "rd";
    }
    return "?";
}

std::string_view size_name(instr::Size size) {
    switch (size) {
    case instr::Size::B:
        return "b";
    case instr::Size::W:
        return "w";
    case instr::Size::D:
        return "d";
    case instr::Size::Q:
        return "q";
    }
    return "?";
}

std::vector<std::string_view> tokenize(std::string_view s) {
    std::vector<std::string_view> tokens;
    size_t i = 0;
    while (i < s.size()) {
        while (i < s.size() && std::isspace(static_cast<unsigned char>(s[i])))
            ++i;
        if (i >= s.size())
            break;
        size_t j = i;
        while (j < s.size() && !std::isspace(static_cast<unsigned char>(s[j])))
            ++j;
        tokens.push_back(s.substr(i, j - i));
        i = j;
    }
    return tokens;
}

std::optional<instr::Size> parse_size(std::string_view s) {
    for (uint8_t i = 1; i <= 8; i *= 2) {
        auto size = static_cast<instr::Size>(i);
        if (size_name(size) == s)
            return size;
    }
    return std::nullopt;
}

std::optional<instr::Register> parse_reg(std::string_view s) {
    for (uint8_t i = 0; i < 16; ++i) {
        auto reg = static_cast<instr::Register>(i);
        if (reg_name(reg) == s)
            return reg;
    }
    return std::nullopt;
}

std::optional<uint32_t> parse_num(std::string_view s) {
    if (s.empty())
        return std::nullopt;
    uint32_t value = 0;
    auto [ptr, ec] = std::from_chars(s.data(), s.data() + s.size(), value);
    if (ec != std::errc{} || ptr != s.data() + s.size())
        return std::nullopt;
    return value;
}

} // namespace

std::expected<void, std::string> instr::Instruction::validate() {
    auto type = this->type();
    switch (type) {
    case instr::InstructionType::Push: {
        instr::Push instr{this->code};
        if (!is_size(static_cast<uint8_t>(instr.size())))
            return std::unexpected("push option: size must be b, w, d, or q");
        if (!is_reg(static_cast<uint8_t>(instr.src())))
            return std::unexpected("push operand 1: register must be 0-15");
        break;
    }
    case instr::InstructionType::Pop: {
        instr::Pop instr{this->code};
        if (!is_size(static_cast<uint8_t>(instr.size())))
            return std::unexpected("pop option: size must be b, w, d, or q");
        if (!is_reg(static_cast<uint8_t>(instr.dest())))
            return std::unexpected("pop operand 1: register must be 0-15");
        break;
    }
    case instr::InstructionType::Alloc: {
        instr::Alloc instr{this->code};
        if (!is_reg(static_cast<uint8_t>(instr.addr())))
            return std::unexpected("alloc operand 1: register must be 0-15");
        if (!is_reg(static_cast<uint8_t>(instr.size())))
            return std::unexpected("alloc operand 2: register must be 0-15");
        break;
    }
    case instr::InstructionType::Free: {
        instr::Free instr{this->code};
        if (!is_reg(static_cast<uint8_t>(instr.addr())))
            return std::unexpected("free operand 1: register must be 0-15");
        break;
    }
    case instr::InstructionType::Load: {
        instr::Load instr{this->code};
        if (!is_size(static_cast<uint8_t>(instr.size())))
            return std::unexpected("load option: size must be b, w, d, or q");
        if (!is_reg(static_cast<uint8_t>(instr.dest())))
            return std::unexpected("load operand 1: register must be 0-15");
        if (!is_reg(static_cast<uint8_t>(instr.addr())))
            return std::unexpected("load operand 2: register must be 0-15");
        if (!is_reg(static_cast<uint8_t>(instr.offset())))
            return std::unexpected("load operand 3: register must be 0-15");
        break;
    }
    case instr::InstructionType::Store: {
        instr::Store instr{this->code};
        if (!is_size(static_cast<uint8_t>(instr.size())))
            return std::unexpected("store option: size must be b, w, d, or q");
        if (!is_reg(static_cast<uint8_t>(instr.src())))
            return std::unexpected("store operand 1: register must be 0-15");
        if (!is_reg(static_cast<uint8_t>(instr.addr())))
            return std::unexpected("store operand 2: register must be 0-15");
        if (!is_reg(static_cast<uint8_t>(instr.offset())))
            return std::unexpected("store operand 3: register must be 0-15");
        break;
    }
    case instr::InstructionType::Set: {
        instr::Set instr{this->code};
        if (!is_reg(static_cast<uint8_t>(instr.dest())))
            return std::unexpected("set operand 1: register must be 0-15");
        break;
    }
    case instr::InstructionType::Write: {
        instr::Write instr{this->code};
        if (!is_reg(static_cast<uint8_t>(instr.dest())))
            return std::unexpected("write operand 1: register must be 0-15");
        break;
    }
    case instr::InstructionType::Op1: {
        instr::Op1 instr{this->code};
        if (!is_optype1(static_cast<uint8_t>(instr.optype())))
            return std::unexpected("op1 option: op type must be 0-11 or 13-15");
        if (!is_reg(static_cast<uint8_t>(instr.dest())))
            return std::unexpected("op1 operand 1: register must be 0-15");
        if (!is_reg(static_cast<uint8_t>(instr.val1())))
            return std::unexpected("op1 operand 2: register must be 0-15");
        if (!is_reg(static_cast<uint8_t>(instr.val2())))
            return std::unexpected("op1 operand 3: register must be 0-15");
        break;
    }
    case instr::InstructionType::Op2: {
        instr::Op2 instr{this->code};
        if (!is_optype2(static_cast<uint8_t>(instr.optype())))
            return std::unexpected("op2 option: op type must be 0-7");
        if (!is_reg(static_cast<uint8_t>(instr.dest())))
            return std::unexpected("op2 operand 1: register must be 0-15");
        if (!is_reg(static_cast<uint8_t>(instr.val1())))
            return std::unexpected("op2 operand 2: register must be 0-15");
        if (!is_reg(static_cast<uint8_t>(instr.val2())))
            return std::unexpected("op2 operand 3: register must be 0-15");
        break;
    }
    case instr::InstructionType::If: {
        instr::If instr{this->code};
        if (!is_reg(static_cast<uint8_t>(instr.cond())))
            return std::unexpected("if operand 1: register must be 0-15");
        break;
    }
    case instr::InstructionType::Jmp: {
        instr::Jmp instr{this->code};
        if (!is_reg(static_cast<uint8_t>(instr.loc())))
            return std::unexpected("jmp operand 1: register must be 0-15");
        if (!is_reg(static_cast<uint8_t>(instr.offset())))
            return std::unexpected("jmp operand 2: register must be 0-15");
        break;
    }
    case instr::InstructionType::Print: {
        instr::Print instr{this->code};
        if (!is_reg(static_cast<uint8_t>(instr.src())))
            return std::unexpected("print operand 1: register must be 0-15");
        break;
    }
    case instr::InstructionType::Exit: {
        instr::Exit instr{this->code};
        if (!is_reg(static_cast<uint8_t>(instr.src())))
            return std::unexpected("exit operand 1: register must be 0-15");
        break;
    }
    default:
        return std::unexpected(
            "instruction option: undefined instruction type");
    }
    return {};
}

std::string instr::stringify(instr::Instruction instruction) {
    auto type = instruction.type();
    std::string out(type_name(type));
    switch (type) {
    case instr::InstructionType::Push: {
        instr::Push instr{instruction.code};
        out += std::format(" {} {}", size_name(instr.size()),
                           reg_name(instr.src()));
        break;
    }
    case instr::InstructionType::Pop: {
        instr::Pop instr{instruction.code};
        out += std::format(" {} {}", size_name(instr.size()),
                           reg_name(instr.dest()));
        break;
    }
    case instr::InstructionType::Alloc: {
        instr::Alloc instr{instruction.code};
        out += std::format(" {} {}", reg_name(instr.addr()),
                           reg_name(instr.size()));
        break;
    }
    case instr::InstructionType::Free: {
        instr::Free instr{instruction.code};
        out += std::format(" {}", reg_name(instr.addr()));
        break;
    }
    case instr::InstructionType::Load: {
        instr::Load instr{instruction.code};
        out += std::format(" {} {} {} {}", size_name(instr.size()),
                           reg_name(instr.dest()), reg_name(instr.addr()),
                           reg_name(instr.offset()));
        break;
    }
    case instr::InstructionType::Store: {
        instr::Store instr{instruction.code};
        out += std::format(" {} {} {} {}", size_name(instr.size()),
                           reg_name(instr.src()), reg_name(instr.addr()),
                           reg_name(instr.offset()));
        break;
    }
    case instr::InstructionType::Set: {
        instr::Set instr{instruction.code};
        out +=
            std::format(" {} {} {}", static_cast<int>(instr.mask()),
                        reg_name(instr.dest()), static_cast<int>(instr.val()));
        break;
    }
    case instr::InstructionType::Write: {
        instr::Write instr{instruction.code};
        out +=
            std::format(" {} {} {}", static_cast<int>(instr.mask()),
                        reg_name(instr.dest()), static_cast<int>(instr.val()));
        break;
    }
    case instr::InstructionType::Op1: {
        instr::Op1 instr{instruction.code};
        out += std::format(" {} {} {} {}", static_cast<int>(instr.optype()),
                           reg_name(instr.dest()), reg_name(instr.val1()),
                           reg_name(instr.val2()));
        break;
    }
    case instr::InstructionType::Op2: {
        instr::Op2 instr{instruction.code};
        out += std::format(" {} {} {} {}", static_cast<int>(instr.optype()),
                           reg_name(instr.dest()), reg_name(instr.val1()),
                           reg_name(instr.val2()));
        break;
    }
    case instr::InstructionType::If: {
        instr::If instr{instruction.code};
        out += std::format(" {}", reg_name(instr.cond()));
        break;
    }
    case instr::InstructionType::Jmp: {
        instr::Jmp instr{instruction.code};
        out += std::format(" {} {}", reg_name(instr.loc()),
                           reg_name(instr.offset()));
        break;
    }
    case instr::InstructionType::Print: {
        instr::Print instr{instruction.code};
        out += std::format(" {}", reg_name(instr.src()));
        break;
    }
    case instr::InstructionType::Exit: {
        instr::Exit instr{instruction.code};
        out += std::format(" {}", reg_name(instr.src()));
        break;
    }
    }
    return out;
}

std::expected<instr::Instruction, std::string> instr::parse(std::string s) {
    std::vector<std::string_view> tokens = tokenize(s);
    if (tokens.empty())
        return std::unexpected("empty instruction");

    std::string_view name = tokens[0];
    size_t argc = tokens.size() - 1;

    auto build = [](instr::InstructionType type, uint32_t option, uint8_t op1,
                    uint8_t op2, uint8_t op3) {
        return instr::Instruction{static_cast<uint32_t>(type) |
                                  ((option & 0xFu) << 4) |
                                  (static_cast<uint32_t>(op1) << 8) |
                                  (static_cast<uint32_t>(op2) << 16) |
                                  (static_cast<uint32_t>(op3) << 24)};
    };

    auto check_arity =
        [&](size_t expected) -> std::expected<void, std::string> {
        if (argc != expected)
            return std::unexpected(std::format(
                "{}: expected {} operands, got {}", name, expected, argc));
        return {};
    };

    auto get_size = [&](size_t idx) -> std::expected<instr::Size, std::string> {
        auto size = parse_size(tokens[idx]);
        if (!size)
            return std::unexpected(
                std::format("{} option: invalid size '{}'", name, tokens[idx]));
        return *size;
    };

    auto get_reg = [&](size_t idx, std::string_view which)
        -> std::expected<instr::Register, std::string> {
        auto reg = parse_reg(tokens[idx]);
        if (!reg)
            return std::unexpected(std::format("{} {}: invalid register '{}'",
                                               name, which, tokens[idx]));
        return *reg;
    };

    auto get_num = [&](size_t idx, std::string_view which,
                       uint32_t max) -> std::expected<uint32_t, std::string> {
        auto num = parse_num(tokens[idx]);
        if (!num || *num > max)
            return std::unexpected(std::format("{} {}: invalid number '{}'",
                                               name, which, tokens[idx]));
        return *num;
    };

    auto finish = [](instr::Instruction instruction)
        -> std::expected<instr::Instruction, std::string> {
        if (auto result = instruction.validate(); !result)
            return std::unexpected(result.error());
        return instruction;
    };

    if (name == "push") {
        if (auto e = check_arity(2); !e)
            return std::unexpected(e.error());
        auto size = get_size(1);
        if (!size)
            return std::unexpected(size.error());
        auto src = get_reg(2, "operand 1");
        if (!src)
            return std::unexpected(src.error());
        return finish(build(instr::InstructionType::Push,
                            static_cast<uint8_t>(*size),
                            static_cast<uint8_t>(*src), 0, 0));
    }
    if (name == "pop") {
        if (auto e = check_arity(2); !e)
            return std::unexpected(e.error());
        auto size = get_size(1);
        if (!size)
            return std::unexpected(size.error());
        auto dest = get_reg(2, "operand 1");
        if (!dest)
            return std::unexpected(dest.error());
        return finish(build(instr::InstructionType::Pop,
                            static_cast<uint8_t>(*size),
                            static_cast<uint8_t>(*dest), 0, 0));
    }
    if (name == "alloc") {
        if (auto e = check_arity(2); !e)
            return std::unexpected(e.error());
        auto addr = get_reg(1, "operand 1");
        if (!addr)
            return std::unexpected(addr.error());
        auto size = get_reg(2, "operand 2");
        if (!size)
            return std::unexpected(size.error());
        return finish(build(instr::InstructionType::Alloc, 0,
                            static_cast<uint8_t>(*addr),
                            static_cast<uint8_t>(*size), 0));
    }
    if (name == "free") {
        if (auto e = check_arity(1); !e)
            return std::unexpected(e.error());
        auto addr = get_reg(1, "operand 1");
        if (!addr)
            return std::unexpected(addr.error());
        return finish(build(instr::InstructionType::Free, 0,
                            static_cast<uint8_t>(*addr), 0, 0));
    }
    if (name == "load") {
        if (auto e = check_arity(4); !e)
            return std::unexpected(e.error());
        auto size = get_size(1);
        if (!size)
            return std::unexpected(size.error());
        auto dest = get_reg(2, "operand 1");
        if (!dest)
            return std::unexpected(dest.error());
        auto addr = get_reg(3, "operand 2");
        if (!addr)
            return std::unexpected(addr.error());
        auto offset = get_reg(4, "operand 3");
        if (!offset)
            return std::unexpected(offset.error());
        return finish(
            build(instr::InstructionType::Load, static_cast<uint8_t>(*size),
                  static_cast<uint8_t>(*dest), static_cast<uint8_t>(*addr),
                  static_cast<uint8_t>(*offset)));
    }
    if (name == "store") {
        if (auto e = check_arity(4); !e)
            return std::unexpected(e.error());
        auto size = get_size(1);
        if (!size)
            return std::unexpected(size.error());
        auto src = get_reg(2, "operand 1");
        if (!src)
            return std::unexpected(src.error());
        auto addr = get_reg(3, "operand 2");
        if (!addr)
            return std::unexpected(addr.error());
        auto offset = get_reg(4, "operand 3");
        if (!offset)
            return std::unexpected(offset.error());
        return finish(
            build(instr::InstructionType::Store, static_cast<uint8_t>(*size),
                  static_cast<uint8_t>(*src), static_cast<uint8_t>(*addr),
                  static_cast<uint8_t>(*offset)));
    }
    if (name == "set" || name == "write") {
        if (auto e = check_arity(3); !e)
            return std::unexpected(e.error());
        auto mask = get_num(1, "option", 0xF);
        if (!mask)
            return std::unexpected(mask.error());
        auto dest = get_reg(2, "operand 1");
        if (!dest)
            return std::unexpected(dest.error());
        auto val = get_num(3, "operand 2", 0xFFFF);
        if (!val)
            return std::unexpected(val.error());
        auto type = name == "set" ? instr::InstructionType::Set
                                  : instr::InstructionType::Write;
        return finish(build(type, *mask, static_cast<uint8_t>(*dest),
                            static_cast<uint8_t>(*val & 0xFF),
                            static_cast<uint8_t>((*val >> 8) & 0xFF)));
    }
    if (name == "op1" || name == "op2") {
        if (auto e = check_arity(4); !e)
            return std::unexpected(e.error());
        auto optype = get_num(1, "option", 0xF);
        if (!optype)
            return std::unexpected(optype.error());
        auto dest = get_reg(2, "operand 1");
        if (!dest)
            return std::unexpected(dest.error());
        auto val1 = get_reg(3, "operand 2");
        if (!val1)
            return std::unexpected(val1.error());
        auto val2 = get_reg(4, "operand 3");
        if (!val2)
            return std::unexpected(val2.error());
        auto type = name == "op1" ? instr::InstructionType::Op1
                                  : instr::InstructionType::Op2;
        return finish(build(type, *optype, static_cast<uint8_t>(*dest),
                            static_cast<uint8_t>(*val1),
                            static_cast<uint8_t>(*val2)));
    }
    if (name == "if") {
        if (auto e = check_arity(1); !e)
            return std::unexpected(e.error());
        auto cond = get_reg(1, "operand 1");
        if (!cond)
            return std::unexpected(cond.error());
        return finish(build(instr::InstructionType::If, 0,
                            static_cast<uint8_t>(*cond), 0, 0));
    }
    if (name == "jmp") {
        if (auto e = check_arity(2); !e)
            return std::unexpected(e.error());
        auto loc = get_reg(1, "operand 1");
        if (!loc)
            return std::unexpected(loc.error());
        auto offset = get_reg(2, "operand 2");
        if (!offset)
            return std::unexpected(offset.error());
        return finish(build(instr::InstructionType::Jmp, 0,
                            static_cast<uint8_t>(*loc),
                            static_cast<uint8_t>(*offset), 0));
    }
    if (name == "print") {
        if (auto e = check_arity(1); !e)
            return std::unexpected(e.error());
        auto src = get_reg(1, "operand 1");
        if (!src)
            return std::unexpected(src.error());
        return finish(build(instr::InstructionType::Print, 0,
                            static_cast<uint8_t>(*src), 0, 0));
    }
    if (name == "exit") {
        if (auto e = check_arity(1); !e)
            return std::unexpected(e.error());
        auto src = get_reg(1, "operand 1");
        if (!src)
            return std::unexpected(src.error());
        return finish(build(instr::InstructionType::Exit, 0,
                            static_cast<uint8_t>(*src), 0, 0));
    }

    return std::unexpected(std::format("unknown instruction: {}", name));
}

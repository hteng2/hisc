#include "instructions.h"

#include <cstdint>
#include <format>
#include <optional>
#include <string>
#include <string_view>

namespace vm {

namespace {

constexpr bool is_reg(uint8_t reg) { return reg < 16; }

constexpr bool is_size(uint8_t size) {
    return size == 1 || size == 2 || size == 4 || size == 8;
}

constexpr bool is_optype1(uint8_t type) { return type < 16 && type != 12; }

constexpr bool is_optype2(uint8_t type) { return type < 8; }

} // namespace

std::optional<std::string_view> instruction_validate(Instruction instruction) {
    auto type = static_cast<InstructionType>(instruction.code & 0x0f);
    switch (type) {
    case InstructionType::Push:
        if (!is_size(static_cast<uint8_t>(instruction.instr_push.size)))
            return "push option: size must be 1, 2, 4, or 8";
        if (!is_reg(static_cast<uint8_t>(instruction.instr_push.src)))
            return "push operand 1: register must be 0-15";
        break;
    case InstructionType::Pop:
        if (!is_size(static_cast<uint8_t>(instruction.instr_pop.size)))
            return "pop option: size must be 1, 2, 4, or 8";
        if (!is_reg(static_cast<uint8_t>(instruction.instr_pop.dest)))
            return "pop operand 1: register must be 0-15";
        break;
    case InstructionType::Alloc:
        if (!is_reg(static_cast<uint8_t>(instruction.instr_alloc.addr)))
            return "alloc operand 1: register must be 0-15";
        if (!is_reg(static_cast<uint8_t>(instruction.instr_alloc.size)))
            return "alloc operand 2: register must be 0-15";
        break;
    case InstructionType::Free:
        if (!is_reg(static_cast<uint8_t>(instruction.instr_free.addr)))
            return "free operand 1: register must be 0-15";
        break;
    case InstructionType::Load:
        if (!is_size(static_cast<uint8_t>(instruction.instr_load.size)))
            return "load option: size must be 1, 2, 4, or 8";
        if (!is_reg(static_cast<uint8_t>(instruction.instr_load.dest)))
            return "load operand 1: register must be 0-15";
        if (!is_reg(static_cast<uint8_t>(instruction.instr_load.addr)))
            return "load operand 2: register must be 0-15";
        if (!is_reg(static_cast<uint8_t>(instruction.instr_load.offset)))
            return "load operand 3: register must be 0-15";
        break;
    case InstructionType::Store:
        if (!is_size(static_cast<uint8_t>(instruction.instr_store.size)))
            return "store option: size must be 1, 2, 4, or 8";
        if (!is_reg(static_cast<uint8_t>(instruction.instr_store.src)))
            return "store operand 1: register must be 0-15";
        if (!is_reg(static_cast<uint8_t>(instruction.instr_store.addr)))
            return "store operand 2: register must be 0-15";
        if (!is_reg(static_cast<uint8_t>(instruction.instr_store.offset)))
            return "store operand 3: register must be 0-15";
        break;
    case InstructionType::Set:
        if (!is_reg(static_cast<uint8_t>(instruction.instr_set.dest)))
            return "set operand 1: register must be 0-15";
        break;
    case InstructionType::Write:
        if (!is_reg(static_cast<uint8_t>(instruction.instr_write.dest)))
            return "write operand 1: register must be 0-15";
        break;
    case InstructionType::Op1:
        if (!is_optype1(static_cast<uint8_t>(instruction.instr_op1.type)))
            return "op1 option: op type must be 0-11 or 13-15";
        if (!is_reg(static_cast<uint8_t>(instruction.instr_op1.dest)))
            return "op1 operand 1: register must be 0-15";
        if (!is_reg(static_cast<uint8_t>(instruction.instr_op1.val1)))
            return "op1 operand 2: register must be 0-15";
        if (!is_reg(static_cast<uint8_t>(instruction.instr_op1.val2)))
            return "op1 operand 3: register must be 0-15";
        break;
    case InstructionType::Op2:
        if (!is_optype2(static_cast<uint8_t>(instruction.instr_op2.type)))
            return "op2 option: op type must be 0-7";
        if (!is_reg(static_cast<uint8_t>(instruction.instr_op2.dest)))
            return "op2 operand 1: register must be 0-15";
        if (!is_reg(static_cast<uint8_t>(instruction.instr_op2.val1)))
            return "op2 operand 2: register must be 0-15";
        if (!is_reg(static_cast<uint8_t>(instruction.instr_op2.val2)))
            return "op2 operand 3: register must be 0-15";
        break;
    case InstructionType::If:
        if (!is_reg(static_cast<uint8_t>(instruction.instr_if.cond)))
            return "if operand 1: register must be 0-15";
        break;
    case InstructionType::Jmp:
        if (!is_reg(static_cast<uint8_t>(instruction.instr_jmp.loc)))
            return "jmp operand 1: register must be 0-15";
        if (!is_reg(static_cast<uint8_t>(instruction.instr_jmp.offset)))
            return "jmp operand 2: register must be 0-15";
        break;
    case InstructionType::Print:
        if (!is_reg(static_cast<uint8_t>(instruction.instr_print.src)))
            return "print operand 1: register must be 0-15";
        break;
    case InstructionType::Exit:
        if (!is_reg(static_cast<uint8_t>(instruction.instr_exit.src)))
            return "exit operand 1: register must be 0-15";
        break;
    default:
        return "instruction option: undefined instruction type";
    }
    return std::nullopt;
}

namespace {

constexpr std::string_view type_name(InstructionType type) {
    switch (type) {
    case InstructionType::Push:
        return "push";
    case InstructionType::Pop:
        return "pop";
    case InstructionType::Alloc:
        return "alloc";
    case InstructionType::Free:
        return "free";
    case InstructionType::Load:
        return "load";
    case InstructionType::Store:
        return "store";
    case InstructionType::Set:
        return "set";
    case InstructionType::Write:
        return "write";
    case InstructionType::Op1:
        return "op1";
    case InstructionType::Op2:
        return "op2";
    case InstructionType::If:
        return "if";
    case InstructionType::Jmp:
        return "jmp";
    case InstructionType::Print:
        return "print";
    case InstructionType::Exit:
        return "exit";
    }
    return "unknown";
}

std::string_view reg_name(Register reg) {
    return reg_to_str(reg).value_or("?");
}

} // namespace

std::string instruction_stringify(Instruction instruction) {
    if (auto error = instruction_validate(instruction))
        return std::format("error: {}", *error);

    auto type = static_cast<InstructionType>(instruction.code & 0x0f);
    std::string out(type_name(type));
    switch (type) {
    case InstructionType::Push:
        out += std::format(" [size={}] [src={}]",
                           static_cast<int>(instruction.instr_push.size),
                           reg_name(instruction.instr_push.src));
        break;
    case InstructionType::Pop:
        out += std::format(" [size={}] [dest={}]",
                           static_cast<int>(instruction.instr_pop.size),
                           reg_name(instruction.instr_pop.dest));
        break;
    case InstructionType::Alloc:
        out += std::format(" [addr={}] [size={}]",
                           reg_name(instruction.instr_alloc.addr),
                           reg_name(instruction.instr_alloc.size));
        break;
    case InstructionType::Free:
        out += std::format(" [addr={}]", reg_name(instruction.instr_free.addr));
        break;
    case InstructionType::Load:
        out += std::format(" [size={}] [dest={}] [addr={}] [offset={}]",
                           static_cast<int>(instruction.instr_load.size),
                           reg_name(instruction.instr_load.dest),
                           reg_name(instruction.instr_load.addr),
                           reg_name(instruction.instr_load.offset));
        break;
    case InstructionType::Store:
        out += std::format(" [size={}] [src={}] [addr={}] [offset={}]",
                           static_cast<int>(instruction.instr_store.size),
                           reg_name(instruction.instr_store.src),
                           reg_name(instruction.instr_store.addr),
                           reg_name(instruction.instr_store.offset));
        break;
    case InstructionType::Set:
        out += std::format(" [mask={}] [dest={}] [val={}]",
                           static_cast<int>(instruction.instr_set.mask),
                           reg_name(instruction.instr_set.dest),
                           static_cast<int>(instruction.instr_set.val));
        break;
    case InstructionType::Write:
        out += std::format(" [mask={}] [dest={}] [val={}]",
                           static_cast<int>(instruction.instr_write.mask),
                           reg_name(instruction.instr_write.dest),
                           static_cast<int>(instruction.instr_write.val));
        break;
    case InstructionType::Op1:
        out += std::format(" [type={}] [dest={}] [val1={}] [val2={}]",
                           static_cast<int>(instruction.instr_op1.type),
                           reg_name(instruction.instr_op1.dest),
                           reg_name(instruction.instr_op1.val1),
                           reg_name(instruction.instr_op1.val2));
        break;
    case InstructionType::Op2:
        out += std::format(" [type={}] [dest={}] [val1={}] [val2={}]",
                           static_cast<int>(instruction.instr_op2.type),
                           reg_name(instruction.instr_op2.dest),
                           reg_name(instruction.instr_op2.val1),
                           reg_name(instruction.instr_op2.val2));
        break;
    case InstructionType::If:
        out += std::format(" [cond={}]", reg_name(instruction.instr_if.cond));
        break;
    case InstructionType::Jmp:
        out += std::format(" [loc={}] [offset={}]",
                           reg_name(instruction.instr_jmp.loc),
                           reg_name(instruction.instr_jmp.offset));
        break;
    case InstructionType::Print:
        out += std::format(" [src={}]", reg_name(instruction.instr_print.src));
        break;
    case InstructionType::Exit:
        out += std::format(" [src={}]", reg_name(instruction.instr_exit.src));
        break;
    }
    return out;
}

} // namespace vm

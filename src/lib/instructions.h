#ifndef instructions_h
#define instructions_h

#include "memory.h"
#include <cstdint>
#include <optional>
#include <string>
#include <string_view>

namespace vm {
enum class InstructionType : uint8_t {
    Push = 0,
    Pop = 1,
    Alloc = 2,
    Free = 3,
    Load = 4,
    Store = 5,
    Set = 6,
    Write = 7,
    Op1 = 8,
    Op2 = 9,
    If = 10,
    Jmp = 11,
    Print = 14,
    Exit = 15,
};

enum class Optype1 : uint8_t {
    IntAdd = 0,
    IntSub = 1,
    IntMul = 2,
    IntDiv = 3,
    IntMod = 4,
    IntEq = 5,
    IntLt = 6,
    IntGt = 7,
    FloatAdd = 8,
    FloatSub = 9,
    FloatMul = 10,
    FloatDiv = 11,
    FloatEq = 13,
    FloatLt = 14,
    FloatGt = 15,
};

enum class Optype2 : uint8_t {
    Bnot = 0,
    Band = 1,
    Bor = 2,
    Bxor = 3,
    Lnot = 4,
    Land = 5,
    Lor = 6,
    Lxor = 7,
};

enum class Size : uint8_t {
    S1 = 1,
    S2 = 2,
    S4 = 4,
    S8 = 8,
};

typedef uint8_t Mask;

struct Push {
    uint8_t code : 4;
    Size size : 4;
    Register src;
};
struct Pop {
    uint8_t code : 4;
    Size size : 4;
    Register dest;
};
struct Alloc {
    uint8_t code;
    Register addr;
    Register size;
};
struct Free {
    uint8_t code;
    Register addr;
};
struct Load {
    uint8_t code : 4;
    Size size : 4;
    Register dest;
    Register addr;
    Register offset;
};
struct Store {
    uint8_t code : 4;
    Size size : 4;
    Register src;
    Register addr;
    Register offset;
};
struct Set {
    uint8_t code : 4;
    Mask mask : 4;
    Register dest;
    uint16_t val;
};
struct Write {
    uint8_t code : 4;
    Mask mask : 4;
    Register dest;
    uint16_t val;
};
struct Op1 {
    uint8_t code : 4;
    Optype1 type : 4;
    Register dest;
    Register val1;
    Register val2;
};
struct Op2 {
    uint8_t code : 4;
    Optype2 type : 4;
    Register dest;
    Register val1;
    Register val2;
};
struct If {
    uint8_t code;
    Register cond;
};
struct Jmp {
    uint8_t code;
    Register loc;
    Register offset;
};
struct Print {
    uint8_t code;
    Register src;
};
struct Exit {
    uint8_t code;
    Register src;
};

union Instruction {
    uint32_t code;
    InstructionType type;
    Push instr_push;
    Pop instr_pop;
    Alloc instr_alloc;
    Free instr_free;
    Load instr_load;
    Store instr_store;
    Set instr_set;
    Write instr_write;
    Op1 instr_op1;
    Op2 instr_op2;
    If instr_if;
    Jmp instr_jmp;
    Print instr_print;
    Exit instr_exit;
};

std::optional<std::string_view> instruction_validate(Instruction instruction);
std::string instruction_stringify(Instruction instruction);

} // namespace vm

#endif

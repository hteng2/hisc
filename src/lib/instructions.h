#ifndef instructions_h
#define instructions_h

#include <cstdint>
#include <expected>
#include <string>

namespace instr {
enum class Register : uint8_t {
    Cz,
    Pc,
    R0,
    R1,
    R2,
    R3,
    R4,
    R5,
    R6,
    R7,
    R8,
    R9,
    Ra,
    Rb,
    Rc,
    Rd,
};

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
    B = 1,
    W = 2,
    D = 4,
    Q = 8,
};

typedef uint8_t Mask;

// Layout of the 32-bit instruction word:
//   bits  0- 3  instruction type
//   bits  4- 7  option (size / mask / op type)
//   bits  8-15  operand 1
//   bits 16-23  operand 2
//   bits 24-31  operand 3
struct Instruction {
    uint32_t code;

    constexpr InstructionType type() const {
        return static_cast<InstructionType>(field(0, 4));
    }
    constexpr uint32_t field(unsigned shift, unsigned width) const {
        return (code >> shift) & ((uint32_t{1} << width) - 1);
    }
    std::expected<void, std::string> validate();
};

// Per-instruction views over the raw instruction word.
struct Push {
    uint32_t code;
    constexpr Size size() const { return static_cast<Size>((code >> 4) & 0xF); }
    constexpr Register src() const {
        return static_cast<Register>((code >> 8) & 0xFF);
    }
};
struct Pop {
    uint32_t code;
    constexpr Size size() const { return static_cast<Size>((code >> 4) & 0xF); }
    constexpr Register dest() const {
        return static_cast<Register>((code >> 8) & 0xFF);
    }
};
struct Alloc {
    uint32_t code;
    constexpr Register addr() const {
        return static_cast<Register>((code >> 8) & 0xFF);
    }
    constexpr Register size() const {
        return static_cast<Register>((code >> 16) & 0xFF);
    }
};
struct Free {
    uint32_t code;
    constexpr Register addr() const {
        return static_cast<Register>((code >> 8) & 0xFF);
    }
};
struct Load {
    uint32_t code;
    constexpr Size size() const { return static_cast<Size>((code >> 4) & 0xF); }
    constexpr Register dest() const {
        return static_cast<Register>((code >> 8) & 0xFF);
    }
    constexpr Register addr() const {
        return static_cast<Register>((code >> 16) & 0xFF);
    }
    constexpr Register offset() const {
        return static_cast<Register>((code >> 24) & 0xFF);
    }
};
struct Store {
    uint32_t code;
    constexpr Size size() const { return static_cast<Size>((code >> 4) & 0xF); }
    constexpr Register src() const {
        return static_cast<Register>((code >> 8) & 0xFF);
    }
    constexpr Register addr() const {
        return static_cast<Register>((code >> 16) & 0xFF);
    }
    constexpr Register offset() const {
        return static_cast<Register>((code >> 24) & 0xFF);
    }
};
struct Set {
    uint32_t code;
    constexpr Mask mask() const { return static_cast<Mask>((code >> 4) & 0xF); }
    constexpr Register dest() const {
        return static_cast<Register>((code >> 8) & 0xFF);
    }
    constexpr uint16_t val() const {
        return static_cast<uint16_t>((code >> 16) & 0xFFFF);
    }
};
struct Write {
    uint32_t code;
    constexpr Mask mask() const { return static_cast<Mask>((code >> 4) & 0xF); }
    constexpr Register dest() const {
        return static_cast<Register>((code >> 8) & 0xFF);
    }
    constexpr uint16_t val() const {
        return static_cast<uint16_t>((code >> 16) & 0xFFFF);
    }
};
struct Op1 {
    uint32_t code;
    constexpr Optype1 optype() const {
        return static_cast<Optype1>((code >> 4) & 0xF);
    }
    constexpr Register dest() const {
        return static_cast<Register>((code >> 8) & 0xFF);
    }
    constexpr Register val1() const {
        return static_cast<Register>((code >> 16) & 0xFF);
    }
    constexpr Register val2() const {
        return static_cast<Register>((code >> 24) & 0xFF);
    }
};
struct Op2 {
    uint32_t code;
    constexpr Optype2 optype() const {
        return static_cast<Optype2>((code >> 4) & 0xF);
    }
    constexpr Register dest() const {
        return static_cast<Register>((code >> 8) & 0xFF);
    }
    constexpr Register val1() const {
        return static_cast<Register>((code >> 16) & 0xFF);
    }
    constexpr Register val2() const {
        return static_cast<Register>((code >> 24) & 0xFF);
    }
};
struct If {
    uint32_t code;
    constexpr Register cond() const {
        return static_cast<Register>((code >> 8) & 0xFF);
    }
};
struct Jmp {
    uint32_t code;
    constexpr Register loc() const {
        return static_cast<Register>((code >> 8) & 0xFF);
    }
    constexpr Register offset() const {
        return static_cast<Register>((code >> 16) & 0xFF);
    }
};
struct Print {
    uint32_t code;
    constexpr Register src() const {
        return static_cast<Register>((code >> 8) & 0xFF);
    }
};
struct Exit {
    uint32_t code;
    constexpr Register src() const {
        return static_cast<Register>((code >> 8) & 0xFF);
    }
};

std::string stringify(Instruction instruction);
std::expected<Instruction, std::string> parse(std::string s);

} // namespace instr

#endif

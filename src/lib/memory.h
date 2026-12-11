#ifndef memory_h
#define memory_h

#include <cstdint>
#include <optional>
#include <string_view>

namespace vm {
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

constexpr std::optional<std::string_view> reg_to_str(Register reg) {
    switch (reg) {
    case Register::Cz:
        return "cz";
    case Register::Pc:
        return "pc";
    case Register::R0:
        return "r0";
    case Register::R1:
        return "r1";
    case Register::R2:
        return "r2";
    case Register::R3:
        return "r3";
    case Register::R4:
        return "r4";
    case Register::R5:
        return "r5";
    case Register::R6:
        return "r6";
    case Register::R7:
        return "r7";
    case Register::R8:
        return "r8";
    case Register::R9:
        return "r9";
    case Register::Ra:
        return "ra";
    case Register::Rb:
        return "rb";
    case Register::Rc:
        return "rc";
    case Register::Rd:
        return "rd";
    }
    return std::nullopt;
}
} // namespace vm

#endif

#ifndef binary_h
#define binary_h

#include "lib/instructions.h"
#include <cstdint>
#include <vector>
struct Binary {
    std::vector<uint64_t> pool;
    std::vector<instr::Instruction> instructions;
};

#endif

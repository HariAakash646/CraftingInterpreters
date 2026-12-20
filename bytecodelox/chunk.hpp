#pragma once

#include "value.hpp"
#include <cstdint>

#include <vector>

using CodeType = std::uint8_t;

enum class OpCode : CodeType {
    OP_CONSTANT,
    OP_RETURN,
};

struct Chunk {

    void write(CodeType op_code, int line);
    void write(OpCode op_code, int line);   // Try to combine both these into one function. Maybe concepts?

    std::size_t addConstant(Value value);

    std::vector<CodeType> code; 
    std::vector<int> lines;
    ValueArray constants;
};
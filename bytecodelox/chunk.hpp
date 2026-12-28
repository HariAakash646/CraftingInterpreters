#pragma once

#include "common.hpp"
#include "value.hpp"

#include <vector>

enum class OpCode : CodeType {
    OP_CONSTANT,
    OP_NIL,
    OP_TRUE,
    OP_FALSE,
    OP_EQUAL,
    OP_GREATER,
    OP_LESS,
    OP_ADD,
    OP_SUBTRACT,
    OP_MULTIPLY,
    OP_DIVIDE,
    OP_NOT,
    OP_NEGATE,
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
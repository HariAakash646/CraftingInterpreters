#include "debug.hpp"
#include "chunk.hpp"

#include <print>

void disassembleChunk(const Chunk &chunk, const std::string_view name)
{
    std::println("== {} ==", name);
    for (int offset = 0; offset < (int)chunk.code.size();)
    {
        offset = disaddembleInstruction(chunk, offset);
    }
}

static int simpleInstruction(std::string_view name, int offset) {
    std::println("{}", name);
    return offset + 1;
}

static int constantInstruction(std::string_view name, const Chunk &chunk, int offset) {
    CodeType constant = chunk.code[offset + 1];
    std::print("{:16} {:4} '", name, constant);
    printValue(chunk.constants[constant]);
    std::print("'\n");
    return offset + 2;
}

int disaddembleInstruction(const Chunk &chunk, int offset) {
    std::print("{:04} ", offset);

    if(offset > 0 && chunk.lines[offset] == chunk.lines[offset - 1])
        std::print("   | ");
    else
        std::print("{:4} ", chunk.lines[offset]);

    CodeType instruction = chunk.code[offset];
    switch (static_cast<OpCode>(instruction)) {
        case OpCode::OP_CONSTANT:
            return constantInstruction("OP_CONSTANT", chunk, offset);
        case OpCode::OP_RETURN:
            return simpleInstruction("OP_RETURN", offset);
        default:
            std::println("Unknown opcode {}", instruction);
            return offset + 1;
    }
    return 0;
}

void printValue(Value value) {
    std::print("{:g}", value);
}

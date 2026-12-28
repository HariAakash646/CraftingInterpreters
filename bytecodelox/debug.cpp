#include "debug.hpp"
#include "chunk.hpp"
#include "value.hpp"

#include <print>

void disassembleChunk(const Chunk &chunk, const std::string_view name)
{
    std::println("== {} ==", name);
    for (std::size_t offset = 0; offset < chunk.code.size();)
    {
        offset = disassembleInstruction(chunk, offset);
    }
}

static std::size_t simpleInstruction(std::string_view name, std::size_t offset) {
    std::println("{}", name);
    return offset + 1;
}

static std::size_t constantInstruction(std::string_view name, const Chunk &chunk, std::size_t offset) {
    CodeType constant = chunk.code[offset + 1];
    std::print("{:16} {:4} '", name, constant);
    printValue(chunk.constants[constant]);
    std::print("'\n");
    return offset + 2;
}

std::size_t disassembleInstruction(const Chunk &chunk, std::size_t offset) {
    std::print("{:04} ", offset);

    if(offset > 0 && chunk.lines[offset] == chunk.lines[offset - 1])
        std::print("   | ");
    else
        std::print("{:4} ", chunk.lines[offset]);

    CodeType instruction = chunk.code[offset];
    switch (static_cast<OpCode>(instruction)) {
        case OpCode::OP_CONSTANT:
            return constantInstruction("OP_CONSTANT", chunk, offset);
        case OpCode::OP_NIL:
            return simpleInstruction("OP_NIL", offset);
        case OpCode::OP_FALSE:
            return simpleInstruction("OP_FALSE", offset);
        case OpCode::OP_TRUE:
            return simpleInstruction("OP_TRUE", offset);
        case OpCode::OP_ADD:
            return simpleInstruction("OP_ADD", offset);
        case OpCode::OP_SUBTRACT:
            return simpleInstruction("OP_SUBTRACT", offset);
        case OpCode::OP_MULTIPLY:
            return simpleInstruction("OP_MULTIPLY", offset);
        case OpCode::OP_DIVIDE:
            return simpleInstruction("OP_DIVIDE", offset);
        case OpCode::OP_NOT:
            return simpleInstruction("OP_NOT", offset);
        case OpCode::OP_NEGATE:
            return simpleInstruction("OP_NEGATE", offset);
        case OpCode::OP_RETURN:
            return simpleInstruction("OP_RETURN", offset);
        case OpCode::OP_EQUAL:
            return simpleInstruction("OP_EQUAL", offset);
        case OpCode::OP_GREATER:
            return simpleInstruction("OP_GREATER", offset);
        case OpCode::OP_LESS:
            return simpleInstruction("OP_LESS", offset);
        default:
            std::println("Unknown opcode {}", instruction);
            return offset + 1;
    }
    return 0;
}


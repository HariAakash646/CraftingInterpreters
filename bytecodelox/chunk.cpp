#include "chunk.hpp"
#include <utility>

void Chunk::write(CodeType op_code, int line) {
    code.push_back(op_code);
    lines.push_back(line);
}

void Chunk::write(OpCode op_code, int line)
{
    code.push_back(std::to_underlying(op_code));
    lines.push_back(line);
}

std::size_t Chunk::addConstant(Value value) {
    constants.push_back(value);
    return constants.size() - 1;
}

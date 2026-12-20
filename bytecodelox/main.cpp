#include "chunk.hpp"
#include "debug.hpp"

int main(int argc, const char* argv[]) {
    Chunk chunk;
    CodeType constant = static_cast<CodeType>(chunk.addConstant(1.2));
    chunk.write(OpCode::OP_CONSTANT, 42);
    chunk.write(constant, 42);
    chunk.write(OpCode::OP_RETURN, 42);

    disassembleChunk(chunk, "test chunk");

    return 0;
}
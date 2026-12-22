#include "chunk.hpp"
#include "debug.hpp"
#include "vm.hpp"

int main(int argc, const char* argv[]) {
    Chunk chunk;

    CodeType constant = static_cast<CodeType>(chunk.addConstant(1.2));    // This cast will introduce bugs. Have some check here.
    chunk.write(OpCode::OP_CONSTANT, 42);
    chunk.write(constant, 42);

    constant = static_cast<CodeType>(chunk.addConstant(3.4));
    chunk.write(OpCode::OP_CONSTANT, 42);
    chunk.write(constant, 42);

    chunk.write(OpCode::OP_ADD, 42);

    constant = static_cast<CodeType>(chunk.addConstant(5.6));
    chunk.write(OpCode::OP_CONSTANT, 42);
    chunk.write(constant, 42);

    chunk.write(OpCode::OP_DIVIDE, 42);
    chunk.write(OpCode::OP_NEGATE, 42);
    
    chunk.write(OpCode::OP_RETURN, 42);

    VM vm(chunk);
    disassembleChunk(chunk, "test chunk");
    vm.interpret();

    return 0;
}
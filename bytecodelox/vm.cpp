#include "vm.hpp"

#include "chunk.hpp"
#include "common.hpp"
#include "debug.hpp"
#include "value.hpp"

#include <print>
#include <functional>

VM::VM(const Chunk &chunk) : chunk(chunk), ip(chunk.code.data())
{
    resetStack();
}

InterpretResult VM::interpret() {
    auto read_byte = [&] () {return *ip++;};
    auto read_constant = [&] () {return chunk.constants[read_byte()];};

    for(;;) {

        #ifdef DEBUG_TRACE_EXECUTION
            std::print("        ");
            for(Value* slot = stack.data(); slot < stackTop; slot++) {
                std::print("[ ");
                printValue(*slot);
                std::print(" ]");
            }
            std::print("\n");
            disassembleInstruction(chunk, static_cast<std::size_t>(ip - chunk.code.data()));
        #endif
        CodeType instruction = read_byte();

        switch (static_cast<OpCode>(instruction)) {
            case OpCode::OP_RETURN: {
                printValue(pop());
                std::print("\n");
                return InterpretResult::INTERPRET_OK;
            }
            case OpCode::OP_ADD: {
                binaryOp<std::plus<>{}>();
                break;
            }
            case OpCode::OP_SUBTRACT: {
                binaryOp<std::minus<>{}>();
                break;
            }
            case OpCode::OP_MULTIPLY: {
                binaryOp<std::multiplies<>{}>();
                break;
            }
            case OpCode::OP_DIVIDE: {
                binaryOp<std::divides<>{}>();
                break;
            }
            case OpCode::OP_NEGATE: {
                push(-pop());
                break;
            }
            case OpCode::OP_CONSTANT: {
                Value constant = read_constant();
                push(constant);
                break;
            }
        }
    }
}

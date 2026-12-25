#include "vm.hpp"

#include "chunk.hpp"
#include "common.hpp"
#include "compiler.hpp"
#include "debug.hpp"
#include "value.hpp"

#include <memory>
#include <print>
#include <functional>

VM::VM() {
    resetStack();
}

InterpretResult VM::interpret(std::string_view source) {
    chunk = std::make_unique<Chunk>();

    if(!compile(source, chunk)) {
        chunk = nullptr;
        return InterpretResult::INTERPRET_COMPILE_ERROR;
    }

    // std::println("Chunk Size: {}", chunk->code.size());
    // for(auto e : chunk->code) {
    //     std::print("{} ", e);
    // }
    // std::print("\n");
    // return InterpretResult::INTERPRET_OK;

    ip = chunk->code.data();
    InterpretResult result = run();

    return result;
}

InterpretResult VM::run() {
    auto read_byte = [&] () {return *ip++;};
    auto read_constant = [&] () {return chunk->constants[read_byte()];};

    for(;;) {

        #ifdef DEBUG_TRACE_EXECUTION
            std::print("        ");
            for(Value* slot = stack.data(); slot < stackTop; slot++) {
                std::print("[ ");
                printValue(*slot);
                std::print(" ]");
            }
            std::print("\n");
            disassembleInstruction(*chunk, static_cast<std::size_t>(ip - chunk->code.data()));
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

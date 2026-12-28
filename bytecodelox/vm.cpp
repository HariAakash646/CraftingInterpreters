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
        return InterpretResult::COMPILE_ERROR;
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
                return InterpretResult::OK;
            }
            case OpCode::OP_ADD: {
                if(!binaryOp<std::plus<>{}>()) return InterpretResult::RUNTIME_ERROR;
                break;
            }
            case OpCode::OP_SUBTRACT: {
                if(!binaryOp<std::minus<>{}>()) return InterpretResult::RUNTIME_ERROR;
                break;
            }
            case OpCode::OP_MULTIPLY: {
                if(!binaryOp<std::multiplies<>{}>()) return InterpretResult::RUNTIME_ERROR;
                break;
            }
            case OpCode::OP_DIVIDE: {
                if(!binaryOp<std::divides<>{}>()) return InterpretResult::RUNTIME_ERROR;
                break;
            }
            case OpCode::OP_GREATER: {
                if(!binaryOp<std::greater<>{}>()) return InterpretResult::RUNTIME_ERROR;
                break;
            }
            case OpCode::OP_LESS: {
                if(!binaryOp<std::less<>{}>()) return InterpretResult::RUNTIME_ERROR;
                break;
            }
            case OpCode::OP_NOT: push(Value(pop().isFalsey())); break;
            case OpCode::OP_NEGATE: {
                if(!peek(0).isNumber()) {
                    runtimeError("Operand must be a number.");
                    return InterpretResult::RUNTIME_ERROR;
                }
                push(Value(-pop().asNumber()));
                break;
            }
            case OpCode::OP_CONSTANT: {
                Value constant = read_constant();
                push(constant);
                break;
            }
            case OpCode::OP_NIL: push(Value()); break;
            case OpCode::OP_FALSE: push(Value(false)); break;
            case OpCode::OP_TRUE: push(Value(true)); break;
            case OpCode::OP_EQUAL: {
                Value a = pop();
                Value b = pop();
                push(Value(valuesEqual(a, b)));
                break;
            }

        }
    }
}

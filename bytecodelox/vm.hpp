#pragma once

#include "chunk.hpp"

#include <array>
#include <string_view>
#include <memory>

inline constexpr int STACK_MAX = 256;

enum class InterpretResult {
    INTERPRET_OK,
    INTERPRET_COMPILE_ERROR,
    INTERPRET_RUNTIME_ERROR
};

class VM {
public:
    VM();
    InterpretResult interpret(std::string_view source);

private:
    std::unique_ptr<Chunk> chunk;
    const CodeType *ip = nullptr;
    std::array<Value, STACK_MAX> stack;
    Value *stackTop;

    InterpretResult run();

    void resetStack();
    void push(Value value);
    Value pop();

    template <auto Op>
    void binaryOp() {
        Value b = pop();
        Value a = pop();
        push(Op(a, b));
    }
};

inline void VM::resetStack() {
    stackTop = stack.data();
}

inline void VM::push(Value value) {
    *stackTop = value;
    stackTop++;
}

inline Value VM::pop() {
    stackTop--;
    return *stackTop;
}

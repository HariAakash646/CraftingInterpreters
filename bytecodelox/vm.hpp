#pragma once

#include "chunk.hpp"

#include <array>
#include <format>
#include <print>
#include <string_view>
#include <memory>

inline constexpr int STACK_MAX = 256;

enum class InterpretResult {
    OK,
    COMPILE_ERROR,
    RUNTIME_ERROR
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
    Value peek(int distance) const;

    template <auto Op>
    bool binaryOp() {
        if(!peek(0).isNumber() || ! peek(1).isNumber()) {
            runtimeError("Operands must be numbers.");
            return false;
        }
        double b = pop().asNumber();
        double a = pop().asNumber();
        push(Value(Op(a, b)));
        return true;
    }

    template <typename... Args>
    void runtimeError(std::format_string<Args...> format, const Args&&... args) {
        std::println(stderr, format, std::forward<Args>(args)...);

        std::size_t instruction = ip - (chunk->code.data()) - 1;
        int line = chunk->lines[instruction];
        std::println(stderr, "[line {}] in script", line);
        resetStack();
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

inline Value VM::peek(int distance) const {
    return stackTop[-1 - distance];
}

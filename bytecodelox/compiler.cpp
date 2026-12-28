#include "compiler.hpp"
#include "chunk.hpp"
#include "common.hpp"
#include "debug.hpp"
#include "scanner.hpp"

#include <cassert>
#include <cstdlib>
#include <memory>
#include <print>
#include <string_view>
#include <utility>

namespace {

struct Parser {
    Token current;
    Token previous;
    bool hadError = false;
    bool panicMode = false;
};

enum class Precedence {
    NONE,
    ASSIGNMENT,
    OR,
    AND,
    EQUALITY,
    COMPARISON,
    TERM, FACTOR, UNARY, CALL, PRIMARY
};

constexpr Precedence next(Precedence p) {
    return static_cast<Precedence>(static_cast<std::underlying_type_t<Precedence>>(p) + 1);
}

using ParseFn = void (*)(Scanner&);

struct ParseRule {
    ParseFn prefix;
    ParseFn infix;
    Precedence precedence;
};

Parser parser;
Chunk* compilingChunk;

Chunk* currentChunk() {
    return compilingChunk;
}

void errorAt(const Token& token, std::string_view message) {
    if(parser.panicMode) return;
    parser.panicMode = true;
    std::print(stderr, "[line {}] Error", token.line);

    if(token.type == TokenType::EOF_TOK) {
        std::print(stderr, " at end");
    }
    else if(token.type == TokenType::ERROR) {

    }
    else {
        std::print(stderr, " at {}", token.lexeme);
    }

    std::println(stderr, ": {}", message);
    parser.hadError = true;
}

void error(std::string_view message) {
    errorAt(parser.previous, message);
}

void errorAtCurrent(std::string_view message) {
    errorAt(parser.current, message);
}
 
void advance(Scanner &scanner) {
    parser.previous = parser.current;

    while(true) {
        parser.current = scanner.scanToken();
        if(parser.current.type != TokenType::ERROR) break;

        errorAtCurrent(parser.current.lexeme);
    }

    // std::println("{}", std::to_underlying(parser.current.type));
}

void consume(Scanner &scanner, TokenType type, std::string message) {
    if(parser.current.type == type) {
        advance(scanner);
        return;
    }
    errorAtCurrent(message);
}

void emitByte(CodeType byte) {
    // std::println("Byte: {}", byte);
    currentChunk()->write(byte, parser.previous.line);
}

void emitBytes(CodeType byte1, CodeType byte2) {
    // std::println("Byte1: {}, Byte2: {}", byte1, byte2);
    emitByte(byte1);
    emitByte(byte2);
}

void emitReturn() {
    // std::println("return");
    emitByte(std::to_underlying(OpCode::OP_RETURN));
}

CodeType makeConstant(Value value) {
    int constant = currentChunk()->addConstant(value);
    if(constant > CODETYPE_MAX) {
        error("Too many constants in one chunk.");
        return 0;
    }

    return static_cast<CodeType>(constant);
}

void emitConstant(Value value) {
    emitBytes(std::to_underlying(OpCode::OP_CONSTANT), makeConstant(value));
}

void endCompiler() {
    emitReturn();
    #ifdef DEBUG_PRINT_CODE
        if(!parser.hadError) disassembleChunk(*currentChunk(), "code");
    #endif
}

void expression(Scanner& scanner);
void parsePrecedence(Scanner &scanner, Precedence precedence);

const ParseRule& getRule(TokenType type);

void binary(Scanner& scanner) {
    TokenType operatorType = parser.previous.type;
    const ParseRule &rule = getRule(operatorType);
    parsePrecedence(scanner, next(rule.precedence));
    switch (operatorType) {
        case TokenType::BANG_EQUAL: emitBytes(std::to_underlying(OpCode::OP_EQUAL), std::to_underlying(OpCode::OP_NOT)); break;
        case TokenType::EQUAL_EQUAL: emitByte(std::to_underlying(OpCode::OP_EQUAL)); break;
        case TokenType::GREATER_EQUAL: emitBytes(std::to_underlying(OpCode::OP_LESS), std::to_underlying(OpCode::OP_NOT)); break;
        case TokenType::GREATER: emitByte(std::to_underlying(OpCode::OP_GREATER)); break;
        case TokenType::LESS_EQUAL: emitBytes(std::to_underlying(OpCode::OP_GREATER), std::to_underlying(OpCode::OP_NOT)); break;
        case TokenType::LESS: emitByte(std::to_underlying(OpCode::OP_LESS)); break;
        case TokenType::PLUS: emitByte(std::to_underlying(OpCode::OP_ADD)); break;
        case TokenType::MINUS: emitByte(std::to_underlying(OpCode::OP_SUBTRACT)); break;
        case TokenType::STAR: emitByte(std::to_underlying(OpCode::OP_MULTIPLY)); break;
        case TokenType::SLASH: emitByte(std::to_underlying(OpCode::OP_DIVIDE)); break;
        default: return;
    }
}

void literal(Scanner&) {
    switch (parser.previous.type) {
        case TokenType::FALSE: emitByte(std::to_underlying(OpCode::OP_FALSE)); break;
        case TokenType::TRUE: emitByte(std::to_underlying(OpCode::OP_TRUE)); break;
        case TokenType::NIL: emitByte(std::to_underlying(OpCode::OP_NIL)); break;
        default: return;
    }
}

void grouping(Scanner &scanner) {
    expression(scanner);
    consume(scanner, TokenType::RIGHT_PAREN, "Expect ')' after expression.");
}

void number(Scanner&) {
    double value = 0;
    std::from_chars(parser.previous.lexeme.data(),
                    parser.previous.lexeme.data() + parser.previous.lexeme.size(),
                    value);
    emitConstant(Value(value));
}

void unary(Scanner& scanner) {
    TokenType operatorType = parser.previous.type;

    parsePrecedence(scanner, Precedence::UNARY);

    switch (operatorType) {
        case TokenType::MINUS: emitByte(std::to_underlying(OpCode::OP_NEGATE)); break;
        case TokenType::BANG: emitByte(std::to_underlying(OpCode::OP_NOT)); break;
        default: return;
    }
} 

inline constexpr auto rules = [] {
    std::array<ParseRule, std::to_underlying(TokenType::EOF_TOK) + 1> r{};   // every entry {nullptr, nullptr, NONE}

    auto set = [&](TokenType t, ParseFn prefix, ParseFn infix, Precedence p) {
        r[std::to_underlying(t)] = {prefix, infix, p};
    };

    set(TokenType::LEFT_PAREN,  grouping, nullptr, Precedence::NONE);
    set(TokenType::BANG, unary, nullptr, Precedence::NONE);
    set(TokenType::MINUS,       unary,    binary,  Precedence::TERM);
    set(TokenType::PLUS,        nullptr,  binary,  Precedence::TERM);
    set(TokenType::SLASH,       nullptr,  binary,  Precedence::FACTOR);
    set(TokenType::STAR,        nullptr,  binary,  Precedence::FACTOR);
    set(TokenType::NUMBER,      number,   nullptr, Precedence::NONE);
    set(TokenType::FALSE, literal, nullptr, Precedence::NONE);
    set(TokenType::TRUE, literal, nullptr, Precedence::NONE);
    set(TokenType::NIL, literal, nullptr, Precedence::NONE);

    set(TokenType::BANG_EQUAL, nullptr, binary, Precedence::EQUALITY);
    set(TokenType::EQUAL_EQUAL, nullptr, binary, Precedence::EQUALITY);
    set(TokenType::GREATER, nullptr, binary, Precedence::COMPARISON);
    set(TokenType::GREATER_EQUAL, nullptr, binary, Precedence::COMPARISON);
    set(TokenType::LESS, nullptr, binary, Precedence::COMPARISON);
    set(TokenType::LESS_EQUAL, nullptr, binary, Precedence::COMPARISON);
    return r;
}();

const ParseRule& getRule(TokenType type) {
    return rules[std::to_underlying(type)];
}

void parsePrecedence(Scanner& scanner, Precedence precedence) {
    advance(scanner);
    ParseFn prefixRule = getRule(parser.previous.type).prefix;
    if(prefixRule == NULL) {
        error("Expect expression.");
        return;
    }
    prefixRule(scanner);

    while(std::to_underlying(precedence) <= std::to_underlying(getRule(parser.current.type).precedence)) {
        // std::println("Last token: {}", std::to_underlying(parser.current.type));
        advance(scanner);
        ParseFn infixRule = getRule(parser.previous.type).infix;
        infixRule(scanner);
    }
}

void expression(Scanner &scanner) {
    parsePrecedence(scanner, Precedence::ASSIGNMENT);
}

}

bool compile(std::string_view source, std::unique_ptr<Chunk> &chunk) {
    Scanner scanner{source};
    compilingChunk = chunk.get();

    parser.hadError = false;
    parser.panicMode = false;

    advance(scanner);
    expression(scanner);
    consume(scanner, TokenType::EOF_TOK, "Expect end of expression.");
    endCompiler();
    return !parser.hadError;
}


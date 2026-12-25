#pragma once

#include <string_view>

enum class TokenType
{
    // Single-character tokens
    LEFT_PAREN,
    RIGHT_PAREN,
    LEFT_BRACE,
    RIGHT_BRACE,
    COMMA,
    DOT,
    MINUS,
    PLUS,
    SEMICOLON,
    SLASH,
    STAR,

    // One or two character tokens
    BANG,
    BANG_EQUAL,
    EQUAL,
    EQUAL_EQUAL,
    GREATER,
    GREATER_EQUAL,
    LESS,
    LESS_EQUAL,

    // Literals.
    IDENTIFIER,
    STRING,
    NUMBER,

    // Keywords.
    AND,
    CLASS,
    ELSE,
    FALSE,
    FUN,
    FOR,
    IF,
    NIL,
    OR,
    PRINT,
    RETURN,
    SUPER,
    THIS,
    TRUE,
    VAR,
    WHILE,

    ERROR,
    EOF_TOK,
    Count
};

class Scanner;

struct Token {

    Token() = default;
    Token(TokenType type, std::string_view lexeme, int line) : type(type), lexeme(lexeme), line(line) {}

    TokenType type;
    std::string_view lexeme;
    int line;
};

class Scanner {
public:
    Scanner(std::string_view source);

    Token scanToken();

private:
    const char* start;
    const char* current;
    int line = 1;

    bool isAtEnd() const {
        return *current == '\0';
    }
    Token makeToken(TokenType type) const {
        return Token(type, std::string_view(start, current - start), line);
    }

    Token errorToken(std::string_view message) const {
        return Token(TokenType::ERROR, message, message.length());
    }

    char advance() {
        return *current++;
    }

    bool match(char expected);

    void skipWhitespace();

    char peek() const {
        return *current;
    }

    char peekNext() const {
        if(isAtEnd()) return '\0';
        return current[1];
    }

    Token string();
    Token number();
    Token identifier();

    TokenType identifierType();
    TokenType checkKeyword(int start, int length, std::string_view rest, TokenType type) const;

    static constexpr bool isDigit(char c) {
        return c >= '0' && c <= '9';
    }
    static constexpr bool isAlpha(char c) {
        return (c >= 'a' && c <= 'z') ||
               (c >= 'A' && c <= 'Z') ||
                c == '_';
    }
};

inline bool Scanner::match(char expected) {
    if(isAtEnd()) return false;
    if(*current != expected) return false;
    current++;
    return true;
}

inline Token Scanner::string() {
    while(peek() != '"' && !isAtEnd()) {
        if(peek() == '\n') line++;
        advance();
    }

    if(isAtEnd()) return errorToken("Unterminated string.");

    advance();
    return makeToken(TokenType::STRING);
}

inline Token Scanner::number() {
    while(isDigit(peek())) advance();

    if(peek() == '.' && isDigit(peekNext())) {
        advance();

        while(isDigit(peek())) advance();
    }

    return makeToken(TokenType::NUMBER);
}
inline Token Scanner::identifier() {
    while(isAlpha(peek()) || isDigit(peek())) advance();
    return makeToken(identifierType());
}

inline TokenType Scanner::identifierType() {
    switch(*start) {
        case 'a': return checkKeyword(1, 2, "nd", TokenType::AND);
        case 'c': return checkKeyword(1, 4, "lass", TokenType::CLASS);
        case 'e': return checkKeyword(1, 3, "lse", TokenType::ELSE);
        case 'f':
            if (current - start > 1) {
                switch (start[1]) {
                    case 'a': return checkKeyword(2, 3, "lse", TokenType::FALSE);
                    case 'o': return checkKeyword(2, 1, "r", TokenType::FOR);
                    case 'u': return checkKeyword(2, 1, "n", TokenType::FUN);
                }
            }
            break;
        case 'i': return checkKeyword(1, 1, "f", TokenType::IF);
        case 'n': return checkKeyword(1, 2, "il", TokenType::NIL);
        case 'o': return checkKeyword(1, 1, "r", TokenType::OR);
        case 'p': return checkKeyword(1, 4, "rint", TokenType::PRINT);
        case 'r': return checkKeyword(1, 5, "eturn", TokenType::RETURN);
        case 's': return checkKeyword(1, 4, "uper", TokenType::SUPER);
        case 't':
            if (current - start > 1) {
                switch (start[1]) {
                    case 'h': return checkKeyword(2, 2, "is", TokenType::THIS);
                    case 'r': return checkKeyword(2, 2, "ue", TokenType::TRUE);
                }
            }
            break;
        case 'v': return checkKeyword(1, 2, "ar", TokenType::VAR);
        case 'w': return checkKeyword(1, 4, "hile", TokenType::WHILE);
    }
    return TokenType::IDENTIFIER;
}

inline TokenType Scanner::checkKeyword(int keyword_start, int keyword_length, std::string_view rest, TokenType type) const {
    if(static_cast<int>(current - start) == keyword_start + keyword_length && std::string_view(start + keyword_start, keyword_length) == rest) 
        return type;
    return TokenType::IDENTIFIER; 
}
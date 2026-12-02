#pragma once

#include "token.h"
#include "token_type.h"
#include <vector>
#include <string>
#include <unordered_map>

class Scanner
{
private:
    using TokenType = TokenTypeNS::TokenType;
    std::string source;
    std::vector<Token> tokens;
    std::size_t start = 0;
    std::size_t current = 0;
    std::size_t line = 0;

    std::unordered_map<std::string, TokenType> keywords = {
        {"and", TokenType::AND},
        {"class", TokenType::CLASS},
        {"else", TokenType::ELSE},
        {"false", TokenType::FALSE},
        {"for", TokenType::FOR},
        {"fun", TokenType::FUN},
        {"if", TokenType::IF},
        {"nil", TokenType::NIL},
        {"or", TokenType::OR},
        {"print", TokenType::PRINT},
        {"return", TokenType::RETURN},
        {"super", TokenType::SUPER},
        {"this", TokenType::THIS},
        {"true", TokenType::TRUE},
        {"var", TokenType::VAR},
        {"while", TokenType::WHILE}
    };

    bool is_at_end();
    void scan_token();
    char advance();
    void add_token(TokenTypeNS::TokenType type);
    void add_token(TokenTypeNS::TokenType type, Literal literal);
    bool match(char expected);
    char peek();
    void string();
    bool is_digit(char c);
    void number();
    char peek_next();
    bool is_alpha(char c);
    bool is_alphanumeric(char c);
    void identifier();

public:
    Scanner(std::string source);

    std::vector<Token> scan_tokens();
};
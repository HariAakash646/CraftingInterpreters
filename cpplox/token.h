#pragma once

#include "token_type.h"
#include <string>
#include <variant>

typedef std::variant<std::monostate, double, std::string> Literal;

class Token
{
private:
    TokenTypeNS::TokenType type;
    std::string lexeme;
    Literal literal;
    int line;

public:
    Token(TokenTypeNS::TokenType type, std::string lexeme, Literal literal, int line);

    std::string to_string();
};
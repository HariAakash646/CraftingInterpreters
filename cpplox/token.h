#pragma once

#include "token_type.h"
#include <string>
#include <variant>

using Object = std::variant<std::monostate, double, std::string>;

class Token
{
private:
    TokenTypeNS::TokenType type;
    std::string lexeme;
    Object literal;
    int line;

public:
    Token(TokenTypeNS::TokenType type, std::string lexeme, Object literal, int line);

    std::string to_string();
};
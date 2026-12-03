#pragma once

#include "token_type.h"
#include <string>
#include <variant>

using Object = std::variant<std::monostate, double, std::string>;

std::string object_to_string(const Object &object);

class Token
{
private:
    TokenTypeNS::TokenType type;
    Object literal;
    int line;

public:
    std::string lexeme;

    Token(TokenTypeNS::TokenType type, std::string lexeme, Object literal, int line);

    std::string to_string();
};
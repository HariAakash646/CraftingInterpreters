#pragma once

#include "token_type.h"
#include "lox_types.h"

#include <string>
#include <variant>

std::string object_to_string(const Object &object);

struct Token
{
    TokenTypeNS::TokenType type;
    Object literal;
    int line;
    std::string lexeme;

    Token(TokenTypeNS::TokenType type, std::string lexeme, Object literal, int line);

    std::string to_string();
};
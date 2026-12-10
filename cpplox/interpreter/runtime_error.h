#pragma once
#include "token.h"
#include <stdexcept>

struct RuntimeError : std::runtime_error
{
    Token token;

    RuntimeError(Token token, std::string message) : std::runtime_error(message), token(token) {}
};
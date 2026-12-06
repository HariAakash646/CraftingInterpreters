#pragma once

#include <stdexcept>
#include "token.h"

struct RuntimeError : std::runtime_error {
    Token token;

    RuntimeError(Token token, std::string message) : std::runtime_error(message), token(token) {}
};
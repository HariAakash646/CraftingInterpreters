#pragma once

#include "lox_types.h"
#include "interpreter.h"

#include <string>

struct LoxCallable
{
    virtual Object call(Interpreter &interpreter, const std::vector<Object> &arguments) = 0;

    virtual std::size_t arity() = 0;

    virtual std::string to_string() = 0;
};
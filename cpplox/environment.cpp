#include "environment.h"

#include "interpreter.h"

#include <format>

void Environment::define(const std::string &name, const Object &value)
{
    values[name] = value;
}

Object Environment::get(const Token &name) const
{
    if (values.contains(name.lexeme))
    {
        return values.at(name.lexeme);
    }

    throw RuntimeError(name, std::format("Undefined variable '{}'.", name.lexeme));
}

void Environment::assign(const Token &name, const Object &value)
{
    if(values.contains(name.lexeme)) {
        values[name.lexeme] = value;
        return;
    }

    throw RuntimeError(name, std::format("Undefined variable '{}'.", name.lexeme));
}

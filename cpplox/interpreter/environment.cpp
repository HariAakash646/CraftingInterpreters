#include "environment.h"

#include "runtime_error.h"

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

    if (enclosing != nullptr)
    {
        // std::cout << "Not null enclosure " << level << std::endl;
        return enclosing->get(name);
    }

    throw RuntimeError(name, std::format("Undefined variable '{}'.", name.lexeme));
}

void Environment::assign(const Token &name, const Object &value)
{
    if (values.contains(name.lexeme))
    {
        values[name.lexeme] = value;
        return;
    }

    if (enclosing != nullptr)
    {
        enclosing->assign(name, value);
        return;
    }

    throw RuntimeError(name, std::format("Undefined variable '{}'.", name.lexeme));
}

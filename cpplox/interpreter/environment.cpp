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

Object Environment::get_at(int distance, const std::string &name) const
{
    return ancestor(distance)->values.at(name);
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

void Environment::assign_at(int distance, const Token &name, const Object &value)
{
    ancestor(distance)->values[name.lexeme] = value;
}

std::shared_ptr<Environment> Environment::ancestor(int distance) const
{
    std::shared_ptr<Environment> environment = std::make_shared<Environment>(*this);
    for (int i = 0; i < distance; i++)
    {
        environment = environment->enclosing;
    }
    return environment;
}

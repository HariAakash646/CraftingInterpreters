#pragma once

#include "token.h"

#include <unordered_map>
#include <string>

class Environment
{
public:
    Environment() : enclosing(nullptr) {}

    Environment(Environment *closing) : enclosing(closing) {}

    void define(const std::string &name, const Object &value);

    Object get(const Token &name) const;

    void assign(const Token &name, const Object &value);

private:
    std::unordered_map<std::string, Object> values;
    Environment *enclosing = nullptr;
};
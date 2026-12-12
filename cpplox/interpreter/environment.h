#pragma once

#include "token.h"

#include <memory>
#include <unordered_map>
#include <string>

class Environment
{
public:
    Environment() : enclosing(nullptr) {}

    explicit Environment(std::shared_ptr<Environment> closing) : enclosing(closing) {}

    void define(const std::string &name, const Object &value);

    Object get(const Token &name) const;
    Object get_at(int distance, const std::string &name) const;

    void assign(const Token &name, const Object &value);
    void assign_at(int distance, const Token &name, const Object &value);

    std::shared_ptr<Environment> ancestor(int distance) const;

private:
    std::unordered_map<std::string, Object> values;
    std::shared_ptr<Environment> enclosing = nullptr;
};
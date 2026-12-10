#pragma once

#include "lox_callable.h"

#include <ranges>

class LoxFunction : public LoxCallable
{
public:
    LoxFunction(const ast::Function &declaration) : declaration(declaration) {}

    Object call(Interpreter &interpreter, const std::vector<Object> &arguments) override;

    std::size_t arity() override;

    std::string to_string() override;

private:
    const ast::Function &declaration;
};
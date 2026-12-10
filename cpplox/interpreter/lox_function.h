#pragma once

#include "lox_callable.h"

class LoxFunction : public LoxCallable
{
public:
    LoxFunction(const ast::Function &declaration, const std::shared_ptr<Environment> closure) : declaration(declaration), closure(closure) {}

    Object call(Interpreter &interpreter, const std::vector<Object> &arguments) override;

    std::size_t arity() override;

    std::string to_string() override;

private:
    const ast::Function &declaration;
    const std::shared_ptr<Environment> closure;
};
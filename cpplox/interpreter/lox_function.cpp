#include "lox_function.h"

#include "return.h"

#include <ranges>
#include <format>

Object LoxFunction::call(Interpreter &interpreter, const std::vector<Object> &arguments)
{
    Environment environment(interpreter.globals);
    for (std::size_t i = 0; i < declaration.params->size(); i++)
    {
        environment.define((*declaration.params)[i].lexeme, arguments[i]);
    }

    auto stmts = *declaration.body | std::views::transform([](const auto &p)
                                                           { return p.get(); });
    try {
        interpreter.execute_block(std::vector<ast::Stmt *>(stmts.begin(), stmts.end()), environment);
    }
    catch (const Return &return_value) {
        return return_value.value;
    }
    return std::monostate{};
}

std::size_t LoxFunction::arity() { 
    return declaration.params->size();
}

std::string LoxFunction::to_string() { return std::format("<fn {}>", declaration.name->lexeme); }

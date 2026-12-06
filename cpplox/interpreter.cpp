#include "interpreter.h"

#include <variant>

using namespace TokenTypeNS;

Object Interpreter::visitLiteral(const ast::Literal &expr) const
{
    return expr.value;
}

Object Interpreter::visitGrouping(const ast::Grouping &expr) const
{
    return evaluate(*expr.expression);
}

Object Interpreter::visitUnary(const ast::Unary &expr) const
{
    Object right = evaluate(*expr.right);

    switch (expr.oper.type)
    {
    case TokenType::MINUS:
        if (std::holds_alternative<double>(right))
            return -std::get<double>(right);
        else
            return std::monostate{};
    case TokenType::BANG:
        return !is_truthy(right);
    default:
        return std::monostate{};
    }
}

Object Interpreter::visitBinary(const ast::Binary &expr) const
{
    Object left = evaluate(*expr.left);
    Object right = evaluate(*expr.right);

    switch (expr.oper.type)
    {
    case TokenType::MINUS:
        if (std::holds_alternative<double>(right) && std::holds_alternative<double>(right))
            return std::get<double>(left) - std::get<double>(right);
        else
            return std::monostate{};
    case TokenType::SLASH:
        if (std::holds_alternative<double>(right) && std::holds_alternative<double>(right))
            return std::get<double>(left) / std::get<double>(right);
        else
            return std::monostate{};
    case TokenType::STAR:
        if (std::holds_alternative<double>(right) && std::holds_alternative<double>(right))
            return std::get<double>(left) * std::get<double>(right);
        else
            return std::monostate{};
    case TokenType::PLUS:
        if (std::holds_alternative<double>(right) && std::holds_alternative<double>(right))
            return std::get<double>(left) + std::get<double>(right);
        else if (std::holds_alternative<std::string>(right) && std::holds_alternative<std::string>(right))
            return std::get<std::string>(left) + std::get<std::string>(right);
        else
            return std::monostate{};
    case TokenType::GREATER:
        if (std::holds_alternative<double>(right) && std::holds_alternative<double>(right))
            return std::get<double>(left) > std::get<double>(right);
        else
            return std::monostate{};
    case TokenType::GREATER_EQUAL:
        if (std::holds_alternative<double>(right) && std::holds_alternative<double>(right))
            return std::get<double>(left) >= std::get<double>(right);
        else
            return std::monostate{};
    case TokenType::LESS:
        if (std::holds_alternative<double>(right) && std::holds_alternative<double>(right))
            return std::get<double>(left) < std::get<double>(right);
        else
            return std::monostate{};
    case TokenType::LESS_EQUAL:
        if (std::holds_alternative<double>(right) && std::holds_alternative<double>(right))
            return std::get<double>(left) <= std::get<double>(right);
        else
            return std::monostate{};
    case TokenType::EQUAL_EQUAL:
        return is_equal(left, right);
    case TokenType::BANG_EQUAL:
        return !is_equal(left, right);
    default:
        return std::monostate{};
    }
}

Object Interpreter::evaluate(const ast::Expr &expr) const
{
    return expr.accept(*this);
}

bool Interpreter::is_truthy(const Object &object) const
{
    if (std::holds_alternative<std::monostate>(object))
        return false;
    if (std::holds_alternative<bool>(object))
        return std::get<bool>(object);
    return true;
}

bool Interpreter::is_equal(const Object &left, const Object &right) const {
    return left == right;
}
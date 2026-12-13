#include "interpreter.h"

#include "lox.h"
#include "lox_function.h"
#include "runtime_error.h"
#include "lox_callable.h"
#include "return.h"

#include <variant>
#include <iostream>
#include <ranges>
#include <memory>
#include <chrono>

using namespace TokenTypeNS;

Interpreter::Interpreter() : globals(std::make_shared<Environment>()), environment(globals)
{
    struct clockFun : LoxCallable
    {
        Object call(Interpreter &, const std::vector<Object> &) override
        {
            return std::chrono::duration<double>(
                       std::chrono::steady_clock::now().time_since_epoch())
                .count();
        }

        std::size_t arity() override
        {
            return 0;
        }

        std::string to_string() override
        {
            return "<native fn>";
        }
    };
    globals->define("clock", std::shared_ptr<clockFun>(std::make_shared<clockFun>(clockFun())));
}

Object Interpreter::visitLiteralExpr(const ast::Literal &expr)
{
    return *expr.value;
}

Object Interpreter::visitGroupingExpr(const ast::Grouping &expr)
{
    return evaluate(*expr.expression);
}

Object Interpreter::visitUnaryExpr(const ast::Unary &expr)
{
    Object right = evaluate(*expr.right);

    switch (expr.oper->type)
    {
    case TokenType::MINUS:
        check_number_operand(*expr.oper, right);
        return -std::get<double>(right);
    case TokenType::BANG:
        return !is_truthy(right);
    default:
        return std::monostate{};
    }
}

Object Interpreter::visitBinaryExpr(const ast::Binary &expr)
{
    Object left = evaluate(*expr.left);
    Object right = evaluate(*expr.right);

    switch (expr.oper->type)
    {
    case TokenType::MINUS:
        check_number_operands(*expr.oper, left, right);
        return std::get<double>(left) - std::get<double>(right);
    case TokenType::SLASH:
        check_number_operands(*expr.oper, left, right);
        return std::get<double>(left) / std::get<double>(right);
    case TokenType::STAR:
        check_number_operands(*expr.oper, left, right);
        return std::get<double>(left) * std::get<double>(right);
    case TokenType::PLUS:
        if (std::holds_alternative<double>(left) && std::holds_alternative<double>(right))
            return std::get<double>(left) + std::get<double>(right);
        else if (std::holds_alternative<std::string>(left) && std::holds_alternative<std::string>(right))
            return std::get<std::string>(left) + std::get<std::string>(right);
        else
            throw RuntimeError(*expr.oper, "Operands must be two numbers or two strings.");
    case TokenType::GREATER:
        check_number_operands(*expr.oper, left, right);
        return std::get<double>(left) > std::get<double>(right);
    case TokenType::GREATER_EQUAL:
        check_number_operands(*expr.oper, left, right);
        return std::get<double>(left) >= std::get<double>(right);
    case TokenType::LESS:
        check_number_operands(*expr.oper, left, right);
        return std::get<double>(left) < std::get<double>(right);
    case TokenType::LESS_EQUAL:
        check_number_operands(*expr.oper, left, right);
        return std::get<double>(left) <= std::get<double>(right);
    case TokenType::EQUAL_EQUAL:
        return is_equal(left, right);
    case TokenType::BANG_EQUAL:
        return !is_equal(left, right);
    default:
        return std::monostate{};
    }
}

Object Interpreter::visitVariableExpr(const ast::Variable &expr)
{
    return look_up_variable(*expr.name, expr);
}

Object Interpreter::visitAssignExpr(const ast::Assign &expr)
{
    auto value = evaluate(*expr.value);

    auto dist_it = locals.find(&expr);
    if (dist_it != locals.end())
        environment->assign_at(dist_it->second, *expr.name, value);
    else
        globals->assign(*expr.name, value);

    return value;
}

Object Interpreter::visitLogicalExpr(const ast::Logical &expr)
{
    auto left = evaluate(*expr.left);
    if (expr.oper->type == TokenType::OR)
    {
        if (is_truthy(left))
            return left;
    }
    else
    {
        if (!is_truthy(left))
            return left;
    }
    return evaluate(*expr.right);
}

Object Interpreter::visitCallExpr(const ast::Call &expr)
{
    auto callee = evaluate(*expr.callee);

    std::vector<Object> arguments;
    for (auto &argument : *expr.arguments)
    {
        arguments.push_back(evaluate(*argument));
    }

    if (!std::holds_alternative<std::shared_ptr<LoxCallable>>(callee))
    {
        throw RuntimeError(*expr.paren, "Can only call functions and classes.");
    }

    auto function = std::get<std::shared_ptr<LoxCallable>>(callee);

    if (arguments.size() != function->arity())
    {
        throw RuntimeError(*expr.paren, std::format("Expected {} arguments but got {}.", function->arity(), arguments.size()));
    }

    return function->call(*this, arguments);
}

Object Interpreter::visitBlockStmt(const ast::Block &stmt)
{
    auto stmts = *stmt.statements | std::views::transform([](const auto &p)
                                                          { return p.get(); });
    execute_block(std::vector<ast::Stmt *>(stmts.begin(), stmts.end()), Environment(environment));
    return std::monostate{};
}

Object Interpreter::evaluate(const ast::Expr &expr)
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

bool Interpreter::is_equal(const Object &left, const Object &right) const
{
    return left == right;
}

void Interpreter::check_number_operand(const Token &oper, const Object &operand) const
{
    if (std::holds_alternative<double>(operand))
        return;
    throw RuntimeError(oper, "Operand must be a number.");
}

void Interpreter::check_number_operands(const Token &oper, const Object &left, const Object &right) const
{
    if (std::holds_alternative<double>(left) && std::holds_alternative<double>(right))
        return;
    throw RuntimeError(oper, "Operand must be a number.");
}

void Interpreter::interpret(std::vector<std::unique_ptr<ast::Stmt>> statements)
{
    try
    {
        for (auto &statement : statements)
        {
            execute(*statement);
            all_statements.push_back(std::move(statement));
        }
        // all_statements.insert(all_statements.end(), std::make_move_iterator(statements.begin()), std::make_move_iterator(statements.end()))
    }
    catch (RuntimeError &error)
    {
        Lox::runtime_error(error);
    }
}

Object Interpreter::visitExpressionStmt(const ast::Expression &stmt)
{
    evaluate(*stmt.expression);
    return std::monostate{};
}

Object Interpreter::visitIfStmt(const ast::If &stmt)
{
    if (is_truthy(evaluate(*stmt.condition)))
    {
        execute(*stmt.then_branch);
    }
    else if (stmt.else_branch != nullptr)
    {
        execute(*stmt.else_branch);
    }
    return std::monostate{};
}

Object Interpreter::visitWhileStmt(const ast::While &stmt)
{
    while (is_truthy(evaluate(*stmt.condition)))
    {
        execute(*stmt.body);
    }
    return std::monostate{};
}

Object Interpreter::visitPrintStmt(const ast::Print &stmt)
{
    Object value = evaluate(*stmt.expression);
    std::cout << object_to_string(value) << "\n";
    return std::monostate{};
}

Object Interpreter::visitVarStmt(const ast::Var &stmt)
{
    Object value = std::monostate{};

    if (stmt.initializer != nullptr)
    {
        value = evaluate(*stmt.initializer);
    }

    environment->define(stmt.name->lexeme, value);
    return std::monostate{};
}

Object Interpreter::visitFunctionStmt(const ast::Function &stmt)
{
    LoxFunction function(stmt, environment);
    environment->define(stmt.name->lexeme, std::make_shared<LoxFunction>(function));
    return std::monostate{};
}

Object Interpreter::visitReturnStmt(const ast::Return &stmt)
{
    Object value = std::monostate{};
    if (stmt.value != nullptr)
        value = evaluate(*stmt.value);
    throw Return(value);
}

void Interpreter::execute(const ast::Stmt &stmt)
{
    stmt.accept(*this);
}

Object Interpreter::look_up_variable(const Token &name, const ast::Expr &expr) const
{
    auto dist_it = locals.find(&expr);
    if (dist_it != nullptr)
        return environment->get_at(dist_it->second, name.lexeme);
    else
        return globals->get(name);
}

void Interpreter::execute_block(const std::vector<ast::Stmt *> statements, const Environment &new_env)
{
    std::shared_ptr<Environment> parent_environment = environment;
    try
    {
        environment = std::make_shared<Environment>(new_env);

        for (auto &statement : statements)
        {
            execute(*statement);
        }
    }
    catch (const RuntimeError &error)
    {
        environment = parent_environment;
        throw error;
    }
    catch (const Return &error)
    {
        environment = parent_environment;
        throw error;
    }
    environment = parent_environment;
}

void Interpreter::resolve(const ast::Expr &expr, int depth)
{
    locals[&expr] = depth;
}

#include "resolver.h"

#include "lox.h"

Object Resolver::visitCallExpr(const ast::Call &expr)
{
    resolve(*expr.callee);
    for(auto &argument : *expr.arguments) {
        resolve(*argument);
    }
    return Object();
}

Object Resolver::visitBlockStmt(const ast::Block &stmt)
{
    begin_scope();
    resolve(*stmt.statements);
    end_scope();
    return std::monostate{};
}

Object Resolver::visitExpressionStmt(const ast::Expression &stmt)
{
    resolve(*stmt.expression);
    return Object();
}

Object Resolver::visitIfStmt(const ast::If &stmt)
{
    resolve(*stmt.condition);
    resolve(*stmt.then_branch);
    if(stmt.else_branch != nullptr)
        resolve(*stmt.else_branch);
    return Object();
}

Object Resolver::visitWhileStmt(const ast::While &stmt)
{
    resolve(*stmt.condition);
    resolve(*stmt.body);
    return Object();
}

Object Resolver::visitPrintStmt(const ast::Print &stmt)
{
    resolve(*stmt.expression);
    return Object();
}

Object Resolver::visitVarStmt(const ast::Var &stmt)
{
    declare(*stmt.name);
    if (stmt.initializer != nullptr)
    {
        resolve(*stmt.initializer);
    }
    define(*stmt.name);
    return Object();
}

Object Resolver::visitFunctionStmt(const ast::Function &stmt)
{
    declare(*stmt.name);
    define(*stmt.name);
    resolve_function(stmt, FunctionType::FUNCTION);
    return Object();
}

Object Resolver::visitReturnStmt(const ast::Return &stmt)
{
    if(current_function == FunctionType::NONE) 
        Lox::error(*stmt.keyword, "Can't return from top-level code.");
    if(stmt.value != nullptr)
        resolve(*stmt.value);
    return Object();
}

void Resolver::resolve(const std::vector<std::unique_ptr<ast::Stmt>> &stmts)
{
    for (auto &statement : stmts)
    {
        resolve(*statement);
    }
}

void Resolver::resolve(const ast::Stmt &stmt)
{
    stmt.accept(*this);
}

void Resolver::resolve(const ast::Expr &expr)
{
    expr.accept(*this);
}

void Resolver::begin_scope()
{
    scopes.push_back({});
}

void Resolver::end_scope()
{
    scopes.pop_back();
}

void Resolver::declare(const Token &name)
{
    if (scopes.empty())
        return;
    if(scopes.back().contains(name.lexeme))
        Lox::error(name, "Already a variable with this name in this scope.");
    scopes.back()[name.lexeme] = false;
}

void Resolver::define(const Token &name)
{
    if (scopes.empty())
        return;
    scopes.back()[name.lexeme] = true;
}

void Resolver::resolve_local(const ast::Expr &expr, const Token &name)
{
    for (int i = (int)scopes.size() - 1; i >= 0; i--)
    {
        if (scopes[i].contains(name.lexeme))
        {
            interpreter.resolve(expr, (int)scopes.size() - i - 1);
            return;
        }
    }
}

void Resolver::resolve_function(const ast::Function &function, FunctionType type)
{
    FunctionType enclosing_function = current_function;
    current_function = type;
    begin_scope();
    for(auto const &param : *function.params) {
        declare(param);
        define(param);
    }
    resolve(*function.body);
    current_function = enclosing_function;
    end_scope();
}

Object Resolver::visitLiteralExpr(const ast::Literal&)
{
    return Object();
}

Object Resolver::visitGroupingExpr(const ast::Grouping &expr)
{
    resolve(*expr.expression);
    return Object();
}

Object Resolver::visitUnaryExpr(const ast::Unary &expr)
{
    resolve(*expr.right);
    return Object();
}

Object Resolver::visitBinaryExpr(const ast::Binary &expr)
{
    resolve(*expr.left);
    resolve(*expr.right);
    return Object();
}

Object Resolver::visitVariableExpr(const ast::Variable &expr)
{
    if (!scopes.empty() && map_access<bool>(scopes.back(), expr.name->lexeme) == std::make_unique<bool>(false))
    {
        Lox::error(*expr.name, "Can't read local variable in its own initializer.");
    }

    resolve_local(expr, *expr.name);
    return Object();
}

Object Resolver::visitAssignExpr(const ast::Assign &expr)
{
    resolve(*expr.value);
    resolve_local(expr, *expr.name);
    return Object();
}

Object Resolver::visitLogicalExpr(const ast::Logical &expr)
{
    resolve(*expr.left);
    resolve(*expr.right);
    return Object();
}

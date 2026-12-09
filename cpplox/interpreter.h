#pragma once

#include "Expr.h"
#include "Stmt.h"
#include "token.h"
#include "environment.h"

#include <vector>
#include <stdexcept>

class Interpreter : ast::ExprVisitor, ast::StmtVisitor
{
public:
    Object visitLiteralExpr(const ast::Literal &expr) override;
    Object visitGroupingExpr(const ast::Grouping &expr) override;
    Object visitUnaryExpr(const ast::Unary &expr) override;
    Object visitBinaryExpr(const ast::Binary &expr) override;

    Object visitVariableExpr(const ast::Variable &expr) override;
    Object visitAssignExpr(const ast::Assign &expr) override;

    Object visitLogicalExpr(const ast::Logical &expr) override;

    Object visitBlockStmt(const ast::Block &stmt) override;

    Object visitExpressionStmt(const ast::Expression &stmt) override;
    Object visitIfStmt(const ast::If &stmt) override;
    Object visitWhileStmt(const ast::While &stmt) override;
    Object visitPrintStmt(const ast::Print &stmt) override;

    Object visitVarStmt(const ast::Var &stmt) override;

    void interpret(const std::vector<std::unique_ptr<ast::Stmt>> &statements);

private:
    Environment environment;

    Object evaluate(const ast::Expr &expr);
    bool is_truthy(const Object &object) const;
    bool is_equal(const Object &left, const Object &right) const;

    void check_number_operand(const Token &oper, const Object &operand) const;
    void check_number_operands(const Token &oper, const Object &left, const Object &right) const;

    void execute(const ast::Stmt &stmt);

    void execute_block(const std::vector<ast::Stmt *> statements);
};

struct RuntimeError : std::runtime_error
{
    Token token;

    RuntimeError(Token token, std::string message) : std::runtime_error(message), token(token) {}
};
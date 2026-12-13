#pragma once

#include "Expr.h"
#include "Stmt.h"
#include "token.h"
#include "environment.h"

#include <vector>
#include <memory>

class Interpreter : ast::ExprVisitor, ast::StmtVisitor
{
public:
    Interpreter();

    std::shared_ptr<Environment> globals;

    Object visitLiteralExpr(const ast::Literal &expr) override;
    Object visitGroupingExpr(const ast::Grouping &expr) override;
    Object visitUnaryExpr(const ast::Unary &expr) override;
    Object visitBinaryExpr(const ast::Binary &expr) override;

    Object visitVariableExpr(const ast::Variable &expr) override;
    Object visitAssignExpr(const ast::Assign &expr) override;

    Object visitLogicalExpr(const ast::Logical &expr) override;

    Object visitCallExpr(const ast::Call &expr) override;

    Object visitBlockStmt(const ast::Block &stmt) override;

    Object visitExpressionStmt(const ast::Expression &stmt) override;
    Object visitIfStmt(const ast::If &stmt) override;
    Object visitWhileStmt(const ast::While &stmt) override;
    Object visitPrintStmt(const ast::Print &stmt) override;

    Object visitVarStmt(const ast::Var &stmt) override;
    Object visitFunctionStmt(const ast::Function &stmt) override;
    Object visitReturnStmt(const ast::Return &stmt) override;

    void interpret(std::vector<std::unique_ptr<ast::Stmt>> statements);

    void execute_block(const std::vector<ast::Stmt *> statements, const Environment &new_env);

    void resolve(const ast::Expr &expr, int size);

private:
    std::shared_ptr<Environment> environment;
    std::unordered_map<const ast::Expr*, int> locals;
    std::vector<std::unique_ptr<ast::Stmt>> all_statements;

    Object evaluate(const ast::Expr &expr);
    bool is_truthy(const Object &object) const;
    bool is_equal(const Object &left, const Object &right) const;

    void check_number_operand(const Token &oper, const Object &operand) const;
    void check_number_operands(const Token &oper, const Object &left, const Object &right) const;

    void execute(const ast::Stmt &stmt);

    Object look_up_variable(const Token &name, const ast::Expr &expr) const;
};

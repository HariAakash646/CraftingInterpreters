#include "Expr.h"
#include "Stmt.h"
// #include "Stmt.h"

class Interpreter : ast::ExprVisitor, ast::StmtVisitor
{
public:
    Object visitLiteralExpr(const ast::Literal &expr) const override;
    Object visitGroupingExpr(const ast::Grouping &expr) const override;
    Object visitUnaryExpr(const ast::Unary &expr) const override;
    Object visitBinaryExpr(const ast::Binary &expr) const override;

    void interpret(const ast::Expr &expression) const;

private:
    Object evaluate(const ast::Expr &expr) const;
    bool is_truthy(const Object &object) const;
    bool is_equal(const Object &left, const Object &right) const;

    void check_number_operand(const Token &oper, const Object &operand) const;
    void check_number_operands(const Token &oper, const Object &left, const Object &right) const;
};
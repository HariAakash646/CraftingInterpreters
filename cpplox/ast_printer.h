#pragma once

#include "Expr.h"

class AstPrinter : public ast::ExprVisitor
{
public:
    std::string print(ast::Expr &expr);

    Object visitBinaryExpr(const ast::Binary &expr) override;
    Object visitGroupingExpr(const ast::Grouping &e) override;
    Object visitLiteralExpr(const ast::Literal &e) override;
    Object visitUnaryExpr(const ast::Unary &e) override;

private:
    template <typename... Exprs>
    std::string parenthesize(std::string name, Exprs &...exprs);
};
#pragma once

#include "Expr.h"

class AstPrinter : public ast::ExprVisitor
{
public:
    std::string print(ast::Expr &expr);

    Object visitBinaryExpr(const ast::Binary &expr) const override;
    Object visitGroupingExpr(const ast::Grouping &e) const override;
    Object visitLiteralExpr(const ast::Literal &e) const override;
    Object visitUnaryExpr(const ast::Unary &e) const override;

private:
    template <typename... Exprs>
    std::string parenthesize(std::string name, Exprs &...exprs) const;
};
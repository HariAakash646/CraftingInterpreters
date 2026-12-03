#pragma once

#include "Expr.h"

class AstPrinter : public ast::ExprVisitor {
public:
    std::string print(ast::Expr& expr);

    Object visitBinary(const ast::Binary &expr) const override;
    Object visitGrouping(const ast::Grouping &e) const override;
    Object visitLiteral(const ast::Literal &e) const override;
    Object visitUnary(const ast::Unary &e) const override;

private:
    template <typename... Exprs>
    std::string parenthesize(std::string name, Exprs&... exprs) const;
};
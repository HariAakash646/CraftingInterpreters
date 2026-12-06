#include "Expr.h"

class Interpreter : ast::ExprVisitor {
public:
    
    Object visitLiteral(const ast::Literal &expr) const override;
    Object visitGrouping(const ast::Grouping &expr) const override;
    Object visitUnary(const ast::Unary &expr) const override;
    Object visitBinary(const ast::Binary &expr) const override;

private:
    Object evaluate(const ast::Expr &expr) const;
    bool is_truthy(const Object &object) const;
    bool is_equal(const Object &left, const Object &right) const;
};
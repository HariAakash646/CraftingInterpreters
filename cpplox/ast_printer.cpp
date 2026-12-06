#include "ast_printer.h"
// #include "token_type.h"

// #include <memory>
// #include <iostream>

Object AstPrinter::visitBinaryExpr(const ast::Binary &expr) const
{
    return parenthesize(expr.oper->lexeme, expr.left, expr.right);
}

Object AstPrinter::visitGroupingExpr(const ast::Grouping &expr) const
{
    return parenthesize("group", expr.expression);
}

Object AstPrinter::visitLiteralExpr(const ast::Literal &expr) const
{
    if (std::holds_alternative<std::monostate>(*expr.value))
    {
        return "nil";
    }
    return *expr.value;
}

Object AstPrinter::visitUnaryExpr(const ast::Unary &expr) const
{
    return parenthesize(expr.oper->lexeme, expr.right);
}

template <typename... Exprs>
std::string AstPrinter::parenthesize(std::string name, Exprs &...exprs) const
{
    std::string build = "(" + name;
    ([&](const auto &expr)
     { build += " " + object_to_string(expr->accept(*this)); }(exprs), ...);
    build += ")";

    return build;
}

std::string AstPrinter::print(ast::Expr &expr)
{
    return object_to_string(expr.accept(*this));
}

// int main()
// {
//     ast::Binary expression(std::make_unique<ast::Unary>(ast::Unary(Token(TokenTypeNS::TokenType::MINUS, "-", std::monostate{}, 1), std::make_unique<ast::Literal>(ast::Literal(Object(123.))))),
//                            Token(TokenTypeNS::TokenType::STAR, "*", std::monostate{}, 1), std::make_unique<ast::Grouping>(ast::Grouping(std::make_unique<ast::Literal>(ast::Literal(45.67)))));

//     std::cout << AstPrinter().print(expression);
// }
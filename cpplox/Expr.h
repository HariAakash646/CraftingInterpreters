#pragma once

#include "token.h"

#include <memory>

namespace ast
{

    struct Binary;
    struct Grouping;
    struct Literal;
    struct Unary;

    struct ExprVisitor
    {
        virtual ~ExprVisitor() = default;
        virtual Object visitBinary(const Binary &e) const = 0;
        virtual Object visitGrouping(const Grouping &e) const = 0;
        virtual Object visitLiteral(const Literal &e) const = 0;
        virtual Object visitUnary(const Unary &e) const = 0;
    };

    struct Expr
    {
        virtual ~Expr() = default;
        virtual Object accept(const ExprVisitor &v) const = 0;
    };

    struct Binary : Expr
    {
        Binary(std::unique_ptr<Expr> left, Token oper, std::unique_ptr<Expr> right)
            : left(std::move(left)), oper(std::move(oper)), right(std::move(right)) {}

        std::unique_ptr<Expr> left;
        Token oper;
        std::unique_ptr<Expr> right;
        Object accept(const ExprVisitor &v) const override { return v.visitBinary(*this); }
    };

    struct Grouping : Expr
    {
        Grouping(std::unique_ptr<Expr> expression)
            : expression(std::move(expression)) {}

        std::unique_ptr<Expr> expression;
        Object accept(const ExprVisitor &v) const override { return v.visitGrouping(*this); }
    };

    struct Literal : Expr
    {
        Literal(Object value)
            : value(std::move(value)) {}

        Object value;
        Object accept(const ExprVisitor &v) const override { return v.visitLiteral(*this); }
    };

    struct Unary : Expr
    {
        Unary(Token oper, std::unique_ptr<Expr> right)
            : oper(std::move(oper)), right(std::move(right)) {}

        Token oper;
        std::unique_ptr<Expr> right;
        Object accept(const ExprVisitor &v) const override { return v.visitUnary(*this); }
    };

}
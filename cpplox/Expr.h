#pragma once

#include "token.h"

#include <memory>

namespace ast {

struct Binary;
struct Grouping;
struct Literal;
struct Unary;
struct Variable;

struct ExprVisitor {
	virtual ~ExprVisitor() = default;
	virtual Object visitBinaryExpr(const Binary& e) const = 0;
	virtual Object visitGroupingExpr(const Grouping& e) const = 0;
	virtual Object visitLiteralExpr(const Literal& e) const = 0;
	virtual Object visitUnaryExpr(const Unary& e) const = 0;
	virtual Object visitVariableExpr(const Variable& e) const = 0;
};

struct Expr {
	virtual ~Expr() = default;
	virtual Object accept(const ExprVisitor& v) const = 0;
};

struct Binary : Expr {
	Binary(std::unique_ptr<Expr> left, std::unique_ptr<Token> oper, std::unique_ptr<Expr> right) 
		: left(std::move(left)), oper(std::move(oper)), right(std::move(right)) {}

	std::unique_ptr<Expr> left;
	std::unique_ptr<Token> oper;
	std::unique_ptr<Expr> right;
	Object accept(const ExprVisitor& v) const override { return v.visitBinaryExpr(*this); }
};

struct Grouping : Expr {
	Grouping(std::unique_ptr<Expr> expression) 
		: expression(std::move(expression)) {}

	std::unique_ptr<Expr> expression;
	Object accept(const ExprVisitor& v) const override { return v.visitGroupingExpr(*this); }
};

struct Literal : Expr {
	Literal(std::unique_ptr<Object> value) 
		: value(std::move(value)) {}

	std::unique_ptr<Object> value;
	Object accept(const ExprVisitor& v) const override { return v.visitLiteralExpr(*this); }
};

struct Unary : Expr {
	Unary(std::unique_ptr<Token> oper, std::unique_ptr<Expr> right) 
		: oper(std::move(oper)), right(std::move(right)) {}

	std::unique_ptr<Token> oper;
	std::unique_ptr<Expr> right;
	Object accept(const ExprVisitor& v) const override { return v.visitUnaryExpr(*this); }
};

struct Variable : Expr {
	Variable(std::unique_ptr<Token> name) 
		: name(std::move(name)) {}

	std::unique_ptr<Token> name;
	Object accept(const ExprVisitor& v) const override { return v.visitVariableExpr(*this); }
};

}
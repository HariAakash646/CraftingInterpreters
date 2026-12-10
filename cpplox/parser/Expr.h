#pragma once

#include "token.h"

#include <memory>

#include <vector>

namespace ast {

struct Assign;
struct Binary;
struct Call;
struct Grouping;
struct Literal;
struct Logical;
struct Unary;
struct Variable;

struct ExprVisitor {
	virtual ~ExprVisitor() = default;
	virtual Object visitAssignExpr(const Assign& e) = 0;
	virtual Object visitBinaryExpr(const Binary& e) = 0;
	virtual Object visitCallExpr(const Call& e) = 0;
	virtual Object visitGroupingExpr(const Grouping& e) = 0;
	virtual Object visitLiteralExpr(const Literal& e) = 0;
	virtual Object visitLogicalExpr(const Logical& e) = 0;
	virtual Object visitUnaryExpr(const Unary& e) = 0;
	virtual Object visitVariableExpr(const Variable& e) = 0;
};

struct Expr {
	virtual ~Expr() = default;
	virtual Object accept(ExprVisitor& v) const = 0;
};

struct Assign : Expr {
	Assign(std::unique_ptr<Token> name, std::unique_ptr<Expr> value) 
		: name(std::move(name)), value(std::move(value)) {}

	std::unique_ptr<Token> name;
	std::unique_ptr<Expr> value;
	Object accept(ExprVisitor& v) const override { return v.visitAssignExpr(*this); }
};

struct Binary : Expr {
	Binary(std::unique_ptr<Expr> left, std::unique_ptr<Token> oper, std::unique_ptr<Expr> right) 
		: left(std::move(left)), oper(std::move(oper)), right(std::move(right)) {}

	std::unique_ptr<Expr> left;
	std::unique_ptr<Token> oper;
	std::unique_ptr<Expr> right;
	Object accept(ExprVisitor& v) const override { return v.visitBinaryExpr(*this); }
};

struct Call : Expr {
	Call(std::unique_ptr<Expr> callee, std::unique_ptr<Token> paren, std::unique_ptr<std::vector<std::unique_ptr<ast::Expr>>> arguments) 
		: callee(std::move(callee)), paren(std::move(paren)), arguments(std::move(arguments)) {}

	std::unique_ptr<Expr> callee;
	std::unique_ptr<Token> paren;
	std::unique_ptr<std::vector<std::unique_ptr<ast::Expr>>> arguments;
	Object accept(ExprVisitor& v) const override { return v.visitCallExpr(*this); }
};

struct Grouping : Expr {
	Grouping(std::unique_ptr<Expr> expression) 
		: expression(std::move(expression)) {}

	std::unique_ptr<Expr> expression;
	Object accept(ExprVisitor& v) const override { return v.visitGroupingExpr(*this); }
};

struct Literal : Expr {
	Literal(std::unique_ptr<Object> value) 
		: value(std::move(value)) {}

	std::unique_ptr<Object> value;
	Object accept(ExprVisitor& v) const override { return v.visitLiteralExpr(*this); }
};

struct Logical : Expr {
	Logical(std::unique_ptr<Expr> left, std::unique_ptr<Token> oper, std::unique_ptr<Expr> right) 
		: left(std::move(left)), oper(std::move(oper)), right(std::move(right)) {}

	std::unique_ptr<Expr> left;
	std::unique_ptr<Token> oper;
	std::unique_ptr<Expr> right;
	Object accept(ExprVisitor& v) const override { return v.visitLogicalExpr(*this); }
};

struct Unary : Expr {
	Unary(std::unique_ptr<Token> oper, std::unique_ptr<Expr> right) 
		: oper(std::move(oper)), right(std::move(right)) {}

	std::unique_ptr<Token> oper;
	std::unique_ptr<Expr> right;
	Object accept(ExprVisitor& v) const override { return v.visitUnaryExpr(*this); }
};

struct Variable : Expr {
	Variable(std::unique_ptr<Token> name) 
		: name(std::move(name)) {}

	std::unique_ptr<Token> name;
	Object accept(ExprVisitor& v) const override { return v.visitVariableExpr(*this); }
};

}
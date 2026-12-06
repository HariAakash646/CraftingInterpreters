#pragma once

#include "token.h"

#include "Expr.h"

#include <memory>

namespace ast {

struct Expression;
struct Print;

struct StmtVisitor {
	virtual ~StmtVisitor() = default;
	virtual Object visitExpressionStmt(const Expression& e) const = 0;
	virtual Object visitPrintStmt(const Print& e) const = 0;
};

struct Stmt {
	virtual ~Stmt() = default;
	virtual Object accept(const StmtVisitor& v) const = 0;
};

struct Expression : Stmt {
	Expression(std::unique_ptr<Expr> expression) 
		: expression(std::move(expression)) {}

	std::unique_ptr<Expr> expression;
	Object accept(const StmtVisitor& v) const override { return v.visitExpressionStmt(*this); }
};

struct Print : Stmt {
	Print(std::unique_ptr<Expr> expression) 
		: expression(std::move(expression)) {}

	std::unique_ptr<Expr> expression;
	Object accept(const StmtVisitor& v) const override { return v.visitPrintStmt(*this); }
};

}
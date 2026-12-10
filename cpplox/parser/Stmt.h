#pragma once

#include "token.h"

#include "Expr.h"

#include <memory>

#include <vector>

namespace ast {

struct Block;
struct Expression;
struct Function;
struct If;
struct Print;
struct Return;
struct Var;
struct While;

struct StmtVisitor {
	virtual ~StmtVisitor() = default;
	virtual Object visitBlockStmt(const Block& e) = 0;
	virtual Object visitExpressionStmt(const Expression& e) = 0;
	virtual Object visitFunctionStmt(const Function& e) = 0;
	virtual Object visitIfStmt(const If& e) = 0;
	virtual Object visitPrintStmt(const Print& e) = 0;
	virtual Object visitReturnStmt(const Return& e) = 0;
	virtual Object visitVarStmt(const Var& e) = 0;
	virtual Object visitWhileStmt(const While& e) = 0;
};

struct Stmt {
	virtual ~Stmt() = default;
	virtual Object accept(StmtVisitor& v) const = 0;
};

struct Block : Stmt {
	Block(std::unique_ptr<std::vector<std::unique_ptr<Stmt>>> statements) 
		: statements(std::move(statements)) {}

	std::unique_ptr<std::vector<std::unique_ptr<Stmt>>> statements;
	Object accept(StmtVisitor& v) const override { return v.visitBlockStmt(*this); }
};

struct Expression : Stmt {
	Expression(std::unique_ptr<Expr> expression) 
		: expression(std::move(expression)) {}

	std::unique_ptr<Expr> expression;
	Object accept(StmtVisitor& v) const override { return v.visitExpressionStmt(*this); }
};

struct Function : Stmt {
	Function(std::unique_ptr<Token> name, std::unique_ptr<std::vector<Token>> params, std::unique_ptr<std::vector<std::unique_ptr<ast::Stmt>>> body) 
		: name(std::move(name)), params(std::move(params)), body(std::move(body)) {}

	std::unique_ptr<Token> name;
	std::unique_ptr<std::vector<Token>> params;
	std::unique_ptr<std::vector<std::unique_ptr<ast::Stmt>>> body;
	Object accept(StmtVisitor& v) const override { return v.visitFunctionStmt(*this); }
};

struct If : Stmt {
	If(std::unique_ptr<Expr> condition, std::unique_ptr<Stmt> then_branch, std::unique_ptr<Stmt> else_branch) 
		: condition(std::move(condition)), then_branch(std::move(then_branch)), else_branch(std::move(else_branch)) {}

	std::unique_ptr<Expr> condition;
	std::unique_ptr<Stmt> then_branch;
	std::unique_ptr<Stmt> else_branch;
	Object accept(StmtVisitor& v) const override { return v.visitIfStmt(*this); }
};

struct Print : Stmt {
	Print(std::unique_ptr<Expr> expression) 
		: expression(std::move(expression)) {}

	std::unique_ptr<Expr> expression;
	Object accept(StmtVisitor& v) const override { return v.visitPrintStmt(*this); }
};

struct Return : Stmt {
	Return(std::unique_ptr<Token> keyword, std::unique_ptr<Expr> value) 
		: keyword(std::move(keyword)), value(std::move(value)) {}

	std::unique_ptr<Token> keyword;
	std::unique_ptr<Expr> value;
	Object accept(StmtVisitor& v) const override { return v.visitReturnStmt(*this); }
};

struct Var : Stmt {
	Var(std::unique_ptr<Token> name, std::unique_ptr<Expr> initializer) 
		: name(std::move(name)), initializer(std::move(initializer)) {}

	std::unique_ptr<Token> name;
	std::unique_ptr<Expr> initializer;
	Object accept(StmtVisitor& v) const override { return v.visitVarStmt(*this); }
};

struct While : Stmt {
	While(std::unique_ptr<Expr> condition, std::unique_ptr<Stmt> body) 
		: condition(std::move(condition)), body(std::move(body)) {}

	std::unique_ptr<Expr> condition;
	std::unique_ptr<Stmt> body;
	Object accept(StmtVisitor& v) const override { return v.visitWhileStmt(*this); }
};

}
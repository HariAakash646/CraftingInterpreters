#pragma once

#include "token.h"
#include "Expr.h"
#include "Stmt.h"
#include "token_type.h"

#include <vector>

class Parser
{
public:
    Parser(std::vector<Token> tokens);

    std::vector<std::unique_ptr<ast::Stmt>> parse();

private:
    std::vector<Token> tokens;
    int current = 0;

    std::unique_ptr<ast::Expr> expression();
    std::unique_ptr<ast::Expr> assignment();
    std::unique_ptr<ast::Expr> or_expr();
    std::unique_ptr<ast::Expr> and_expr();
    std::unique_ptr<ast::Expr> equality();
    std::unique_ptr<ast::Expr> comparison();
    std::unique_ptr<ast::Expr> term();
    std::unique_ptr<ast::Expr> factor();
    std::unique_ptr<ast::Expr> unary();
    std::unique_ptr<ast::Expr> call();
    std::unique_ptr<ast::Expr> primary();

    std::unique_ptr<ast::Expr> finish_call(std::unique_ptr<ast::Expr> callee);

    bool match(std::vector<TokenTypeNS::TokenType> types);
    bool check(TokenTypeNS::TokenType type);

    Token advance();
    bool is_at_end();
    Token peek();
    Token previous();

    struct ParseError : std::runtime_error
    {
        ParseError() : std::runtime_error("") {}
    };

    Token consume(TokenTypeNS::TokenType type, std::string message);
    ParseError error(Token token, std::string message);
    void synchronize();

    std::vector<std::unique_ptr<ast::Stmt>> block();
    std::unique_ptr<ast::Stmt> declaration();
    std::unique_ptr<ast::Stmt> var_declaration();

    std::unique_ptr<ast::Stmt> statement();
    std::unique_ptr<ast::Stmt> if_statement();
    std::unique_ptr<ast::Stmt> while_statement();
    std::unique_ptr<ast::Stmt> for_statement();
    std::unique_ptr<ast::Stmt> print_statement();
    std::unique_ptr<ast::Stmt> expression_statement();
    std::unique_ptr<ast::Stmt> return_statement();

    std::unique_ptr<ast::Stmt> function(std::string_view kind);

};
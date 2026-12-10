#include "parser.h"

#include "lox.h"
#include "token_type.h"

#include <memory>
#include <format>

using namespace TokenTypeNS;

Parser::Parser(std::vector<Token> tokens) : tokens(tokens) {}

std::unique_ptr<ast::Expr> Parser::expression()
{
    return assignment();
}

std::unique_ptr<ast::Expr> Parser::assignment()
{
    auto expr = or_expr();

    if (match({TokenType::EQUAL}))
    {
        Token equals = previous();
        auto value = assignment();

        if (auto *var_expr = dynamic_cast<ast::Variable *>(expr.get()))
        {
            return std::make_unique<ast::Assign>(ast::Assign(std::move(var_expr->name), std::move(value)));
        }
        error(equals, "Invalid assignment type.");
    }
    return expr;
}

std::unique_ptr<ast::Expr> Parser::or_expr()
{
    auto expr = and_expr();

    while (match({TokenType::OR}))
    {
        auto oper = previous();
        auto right = and_expr();
        expr = std::make_unique<ast::Logical>(ast::Logical(std::move(expr), std::make_unique<Token>(oper), std::move(right)));
    }
    return expr;
}

std::unique_ptr<ast::Expr> Parser::and_expr()
{
    auto expr = equality();

    while (match({TokenType::AND}))
    {
        auto oper = previous();
        auto right = equality();
        expr = std::make_unique<ast::Logical>(ast::Logical(std::move(expr), std::make_unique<Token>(oper), std::move(right)));
    }
    return expr;
}

std::unique_ptr<ast::Expr> Parser::equality()
{
    auto expr = comparison();
    while (match({TokenType::BANG_EQUAL, TokenType::EQUAL_EQUAL}))
    {
        Token oper = previous();
        auto right = comparison();
        expr = std::make_unique<ast::Binary>(ast::Binary(std::move(expr), std::make_unique<Token>(oper), std::move(right)));
    }

    return expr;
}

std::unique_ptr<ast::Expr> Parser::comparison()
{
    auto expr = term();

    while (match({TokenType::GREATER, TokenType::GREATER_EQUAL, TokenType::LESS, TokenType::LESS_EQUAL}))
    {
        Token oper = previous();
        auto right = term();
        expr = std::make_unique<ast::Binary>(ast::Binary(std::move(expr), std::make_unique<Token>(oper), std::move(right)));
    }

    return expr;
}

std::unique_ptr<ast::Expr> Parser::term()
{
    auto expr = factor();

    while (match({TokenType::PLUS, TokenType::MINUS}))
    {
        Token oper = previous();
        auto right = factor();
        expr = std::make_unique<ast::Binary>(ast::Binary(std::move(expr), std::make_unique<Token>(oper), std::move(right)));
    }

    return expr;
}

std::unique_ptr<ast::Expr> Parser::factor()
{
    auto expr = unary();

    while (match({TokenType::STAR, TokenType::SLASH}))
    {
        Token oper = previous();
        auto right = unary();
        expr = std::make_unique<ast::Binary>(ast::Binary(std::move(expr), std::make_unique<Token>(oper), std::move(right)));
    }

    return expr;
}

std::unique_ptr<ast::Expr> Parser::unary()
{
    if (match({TokenType::BANG, TokenType::MINUS}))
    {
        Token oper = previous();
        auto right = unary();
        return std::make_unique<ast::Unary>(ast::Unary(std::make_unique<Token>(oper), std::move(right)));
    }

    return call();
}

std::unique_ptr<ast::Expr> Parser::call()
{
    auto expr = primary();

    while (true)
    {
        if (match({TokenType::LEFT_PAREN}))
        {
            expr = finish_call(std::move(expr));
        }
        else
            break;
    }

    return expr;
}

std::unique_ptr<ast::Expr> Parser::primary()
{
    if (match({TokenType::TRUE}))
        return std::make_unique<ast::Literal>(ast::Literal(std::make_unique<Object>(true)));
    if (match({TokenType::FALSE}))
        return std::make_unique<ast::Literal>(ast::Literal(std::make_unique<Object>(false)));
    if (match({TokenType::NIL}))
        return std::make_unique<ast::Literal>(ast::Literal(std::make_unique<Object>(std::monostate{})));

    if (match({TokenType::NUMBER, TokenType::STRING}))
    {
        return std::make_unique<ast::Literal>(std::make_unique<Object>(previous().literal));
    }

    if (match({TokenType::IDENTIFIER}))
        return std::make_unique<ast::Variable>(std::make_unique<Token>(previous()));

    if (match({TokenType::LEFT_PAREN}))
    {
        auto expr = expression();
        consume(TokenType::RIGHT_PAREN, "Expect ')' after expression.");
        return std::make_unique<ast::Grouping>(ast::Grouping(std::move(expr)));
    }

    throw error(peek(), "Expect expression.");
}

std::unique_ptr<ast::Expr>
Parser::finish_call(std::unique_ptr<ast::Expr> callee)
{
    std::vector<std::unique_ptr<ast::Expr>> arguments;
    if (!check(TokenType::RIGHT_PAREN))
    {
        do
        {
            if (arguments.size() >= 255)
            {
                error(peek(), "Can't have more than 255 arguments.");
            }
            arguments.push_back(expression());
        } while (match({TokenType::COMMA}));
    }
    auto paren = consume(TokenType::RIGHT_PAREN, "Expect ')' after arguments.");
    return std::make_unique<ast::Call>(ast::Call(std::move(callee), std::make_unique<Token>(paren), std::make_unique<std::vector<std::unique_ptr<ast::Expr>>>(std::move(arguments))));
}

bool Parser::match(std::vector<TokenType> types)
{
    for (auto type : types)
    {
        if (check(type))
        {
            advance();
            return true;
        }
    }
    return false;
}

bool Parser::check(TokenType type)
{
    if (is_at_end())
        return false;
    return peek().type == type;
}

Token Parser::advance()
{
    if (!is_at_end())
        current++;
    return previous();
}

bool Parser::is_at_end()
{
    return peek().type == TokenType::EOF_TOK;
}

Token Parser::peek()
{
    return tokens[current];
}

Token Parser::previous()
{
    return tokens[current - 1];
}

Token Parser::consume(TokenType type, std::string message)
{
    if (check(type))
        return advance();

    throw error(peek(), message);
}

Parser::ParseError Parser::error(Token token, std::string message)
{
    Lox::error(token, message);
    return ParseError();
}

void Parser::synchronize()
{
    advance();
    while (!is_at_end())
    {
        if (previous().type == TokenType::SEMICOLON)
            return;

        switch (peek().type)
        {
        case TokenType::CLASS:
        case TokenType::FOR:
        case TokenType::FUN:
        case TokenType::IF:
        case TokenType::PRINT:
        case TokenType::RETURN:
        case TokenType::VAR:
        case TokenType::WHILE:
            return;
        default:
            break;
        }
        advance();
    }
}

std::vector<std::unique_ptr<ast::Stmt>> Parser::parse()
{
    std::vector<std::unique_ptr<ast::Stmt>> statements;

    while (!is_at_end())
    {
        statements.push_back(declaration());
    }

    return statements;
}

std::vector<std::unique_ptr<ast::Stmt>> Parser::block()
{
    std::vector<std::unique_ptr<ast::Stmt>> statements;

    while (!check(TokenType::RIGHT_BRACE) && !is_at_end())
    {
        statements.push_back(declaration());
    }

    consume(TokenType::RIGHT_BRACE, "Expect '}' after block.");
    return statements;
}

std::unique_ptr<ast::Stmt> Parser::declaration()
{
    try
    {
        if (match({TokenType::FUN}))
            return function("function");
        if (match({TokenType::VAR}))
            return var_declaration();
        return statement();
    }
    catch (const ParseError &)
    {
        synchronize();
        return nullptr;
    }
}

std::unique_ptr<ast::Stmt> Parser::var_declaration()
{
    Token name = consume(TokenType::IDENTIFIER, "Expect variable name.");

    std::unique_ptr<ast::Expr> initializer = nullptr;
    if (match({TokenType::EQUAL}))
    {
        initializer = expression();
    }

    consume(TokenType::SEMICOLON, "Expect ';' after variable declaration.");
    return std::make_unique<ast::Var>(ast::Var(std::make_unique<Token>(name), std::move(initializer)));
}

std::unique_ptr<ast::Stmt> Parser::statement()
{
    if (match({TokenType::IF}))
        return if_statement();
    if (match({TokenType::WHILE}))
        return while_statement();
    if (match({TokenType::FOR}))
        return for_statement();
    if (match({TokenType::PRINT}))
        return print_statement();
    if (match({TokenType::RETURN}))
        return return_statement();
    if (match({TokenType::LEFT_BRACE}))
        return std::make_unique<ast::Block>(ast::Block(std::make_unique<std::vector<std::unique_ptr<ast::Stmt>>>(block())));

    return expression_statement();
}

std::unique_ptr<ast::Stmt> Parser::if_statement()
{
    consume(TokenType::LEFT_PAREN, "Expect '(' after 'if'.");
    auto condition = expression();
    consume(TokenType::RIGHT_PAREN, "Expect ')' after 'if'.");

    auto then_branch = statement();
    std::unique_ptr<ast::Stmt> else_branch = nullptr;

    if (match({TokenType::ELSE}))
    {
        else_branch = statement();
    }

    return std::make_unique<ast::If>(ast::If(std::move(condition), std::move(then_branch), std::move(else_branch)));
}

std::unique_ptr<ast::Stmt> Parser::while_statement()
{
    consume(TokenType::LEFT_PAREN, "Expect '(' after 'while'.");
    auto condition = expression();
    consume(TokenType::RIGHT_PAREN, "Expect ')' after condition.");
    auto body = statement();

    return std::make_unique<ast::While>(ast::While(std::move(condition), std::move(body)));
}

std::unique_ptr<ast::Stmt> Parser::for_statement()
{
    consume(TokenType::LEFT_PAREN, "Expect '(' after 'for'.");

    std::unique_ptr<ast::Stmt> initializer;
    if (match({TokenType::SEMICOLON}))
        initializer = nullptr;
    else if (match({TokenType::VAR}))
        initializer = var_declaration();
    else
        initializer = expression_statement();

    std::unique_ptr<ast::Expr> condition = nullptr;
    if (!check(TokenType::SEMICOLON))
    {
        condition = expression();
    }
    consume(TokenType::SEMICOLON, "Expect ';' after loop condition.");

    std::unique_ptr<ast::Expr> increment = nullptr;
    if (!check(TokenType::RIGHT_PAREN))
    {
        increment = expression();
    }
    consume(TokenType::RIGHT_PAREN, "Expect ')' after for clauses.");

    auto body = statement();

    if (increment != nullptr)
    {
        std::vector<std::unique_ptr<ast::Stmt>> temp_vector;
        temp_vector.push_back(std::move(body));
        temp_vector.push_back(std::make_unique<ast::Expression>(ast::Expression(std::move(increment))));
        body = std::make_unique<ast::Block>(ast::Block(std::make_unique<std::vector<std::unique_ptr<ast::Stmt>>>(std::move(temp_vector))));
    }

    if (condition == nullptr)
    {
        condition = std::make_unique<ast::Literal>(ast::Literal(std::make_unique<Object>(true)));
    }
    body = std::make_unique<ast::While>(ast::While(std::move(condition), std::move(body)));

    if (initializer != nullptr)
    {
        std::vector<std::unique_ptr<ast::Stmt>> temp_vector;
        temp_vector.push_back(std::move(initializer));
        temp_vector.push_back(std::move(body));
        body = std::make_unique<ast::Block>(ast::Block(std::make_unique<std::vector<std::unique_ptr<ast::Stmt>>>(std::move(temp_vector))));
    }

    return body;
}

std::unique_ptr<ast::Stmt> Parser::print_statement()
{
    auto value = expression();
    consume(TokenType::SEMICOLON, "Expect ';' after value.");
    return std::make_unique<ast::Print>(ast::Print(std::move(value)));
}

std::unique_ptr<ast::Stmt> Parser::expression_statement()
{
    auto expr = expression();
    consume(TokenType::SEMICOLON, "Expect ';' after expression.");
    return std::make_unique<ast::Expression>(ast::Expression(std::move(expr)));
}

std::unique_ptr<ast::Stmt> Parser::return_statement()
{
    auto keyword = previous();
    std::unique_ptr<ast::Expr> value = nullptr;

    if(!check(TokenType::SEMICOLON))
        value = expression();
    
    consume(TokenType::SEMICOLON, "Expect ';' after return value.");
    return std::make_unique<ast::Return>(ast::Return(std::make_unique<Token>(keyword), std::move(value)));
}

std::unique_ptr<ast::Stmt> Parser::function(std::string_view kind)
{
    Token name = consume(TokenType::IDENTIFIER, std::format("Expect {} name.", kind));
    consume(TokenType::LEFT_PAREN, std::format("Expect '(' after {} name.", kind));
    std::vector<Token> parameters;
    if (!check(TokenType::RIGHT_PAREN))
    {
        do
        {
            if (parameters.size() >= 255)
            {
                error(peek(), "Can't have more than 255 characters.");
            }
            parameters.push_back(consume(TokenType::IDENTIFIER, "Expect parameter name."));
        } while (match({TokenType::COMMA}));
    }
    consume(TokenType::RIGHT_PAREN, "Expect ')' after parameters.");
    consume(TokenType::LEFT_BRACE, std::format("Expect '{{' before {} body.", kind));
    auto body = block();

    return std::make_unique<ast::Function>(ast::Function(std::make_unique<Token>(name), std::make_unique<std::vector<Token>>(parameters), std::make_unique<std::vector<std::unique_ptr<ast::Stmt>>>(std::move(body))));
}

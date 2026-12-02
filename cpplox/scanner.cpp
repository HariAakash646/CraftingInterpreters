#include "scanner.h"
#include "lox.h"
#include <iostream>

Scanner::Scanner(std::string source) : source(source)
{
}

std::vector<Token> Scanner::scan_tokens()
{
    while (!is_at_end())
    {
        start = current;
        scan_token();
    }

    tokens.push_back(Token(TokenType::EOF_TOK, "", std::monostate{}, line));
    return tokens;
}

bool Scanner::is_at_end()
{
    return current >= source.length();
}

void Scanner::scan_token()
{
    char c = advance();
    switch (c)
    {
    case '(':
        add_token(TokenType::LEFT_PAREN);
        break;
    case ')':
        add_token(TokenType::RIGHT_PAREN);
        break;
    case '{':
        add_token(TokenType::LEFT_BRACE);
        break;
    case '}':
        add_token(TokenType::RIGHT_BRACE);
        break;
    case ',':
        add_token(TokenType::COMMA);
        break;
    case '.':
        add_token(TokenType::DOT);
        break;
    case '-':
        add_token(TokenType::MINUS);
        break;
    case '+':
        add_token(TokenType::PLUS);
        break;
    case ';':
        add_token(TokenType::SEMICOLON);
        break;
    case '*':
        add_token(TokenType::STAR);
        break;
    case '!':
        add_token(match('=') ? TokenType::BANG_EQUAL : TokenType::BANG);
        break;
    case '=':
        add_token(match('=') ? TokenType::EQUAL_EQUAL : TokenType::EQUAL);
        break;
    case '<':
        add_token(match('=') ? TokenType::LESS_EQUAL : TokenType::LESS);
        break;
    case '>':
        add_token(match('=') ? TokenType::GREATER_EQUAL : TokenType::GREATER);
        break;
    case '/':
        if (match('/'))
        {
            while (peek() != '\n' && !is_at_end())
                advance();
        }
        else
        {
            add_token(TokenType::SLASH);
        }
        break;
    case ' ':
    case '\t':
    case '\r':
        break;
    case '\n':
        ++line;
        break;
    case '"':
        string();
        break;

    default:
        if (is_digit(c))
        {
            number();
        }
        else if (is_alpha(c))
        {
            identifier();
        }
        else
        {
            Lox::error(line, "Unexpected character.");
        }
    }
}

char Scanner::advance()
{
    return source[current++];
}

void Scanner::add_token(TokenType type)
{
    add_token(type, std::monostate{});
}

void Scanner::add_token(TokenType type, Literal literal)
{
    std::string text = source.substr(start, current - start);
    tokens.push_back(Token(type, text, literal, line));
}

bool Scanner::match(char expected)
{
    if (!is_at_end())
        return false;
    if (source[current] != expected)
        return false;

    current++;
    return true;
}

char Scanner::peek()
{
    if (is_at_end())
        return '\0';
    return source[current];
}

void Scanner::string()
{
    while (peek() != '"' && !is_at_end())
    {
        if (peek() == '\n')
            ++line;
        advance();
    }

    if (is_at_end())
    {
        Lox::error(line, "Undetermined string.");
        return;
    }

    advance(); // Consume last "

    std::string value = source.substr(start + 1, (current - 1) - (start + 1));
    add_token(TokenType::STRING, value);
}

bool Scanner::is_digit(char c)
{
    return c >= '0' && c <= '9';
}

void Scanner::number()
{
    while (is_digit(peek()))
        advance();

    if (peek() == '.' && is_digit(peek_next()))
    {
        advance();

        while (is_digit(peek()))
            advance();
    }

    add_token(TokenType::NUMBER, std::stod(source.substr(start, current - start)));
}

char Scanner::peek_next()
{
    if (current + 1 >= source.length())
        return '\0';
    return source[current + 1];
}

void Scanner::identifier()
{
    while (is_alphanumeric(peek()))
        advance();

    std::string text = source.substr(start, current - start);

    TokenType type = TokenType::IDENTIFIER;
    auto type_it = keywords.find(text);
    if (type_it != keywords.end())
        type = type_it->second;

    add_token(type);
}

bool Scanner::is_alpha(char c)
{
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_';
}

bool Scanner::is_alphanumeric(char c)
{
    return is_alpha(c) || is_digit(c);
}
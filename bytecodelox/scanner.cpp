#include "scanner.hpp"
#include <string_view>


Scanner::Scanner(std::string_view source) : start(source.data()), current(source.data()) {}

Token Scanner::scanToken() {
    skipWhitespace();
    start = current;

    if(isAtEnd()) return makeToken(TokenType::EOF_TOK);

    char c = advance();
    if(isAlpha(c)) return identifier();
    if(isDigit(c)) return number();

    switch (c)
    {
    case '(':
        return makeToken(TokenType::LEFT_PAREN);
        break;
    case ')':
        return makeToken(TokenType::RIGHT_PAREN);
        break;
    case '{':
        return makeToken(TokenType::LEFT_BRACE);
        break;
    case '}':
        return makeToken(TokenType::RIGHT_BRACE);
        break;
    case ',':
        return makeToken(TokenType::COMMA);
        break;
    case '.':
        return makeToken(TokenType::DOT);
        break;
    case '-':
        return makeToken(TokenType::MINUS);
        break;
    case '+':
        return makeToken(TokenType::PLUS);
        break;
    case ';':
        return makeToken(TokenType::SEMICOLON);
        break;
    case '/':
        return makeToken(TokenType::SLASH);
        break;
    case '*':
        return makeToken(TokenType::STAR);
        break;
    case '!':
        return makeToken(match('=') ? TokenType::BANG_EQUAL : TokenType::BANG);
        break;
    case '=':
        return makeToken(match('=') ? TokenType::EQUAL_EQUAL : TokenType::EQUAL);
        break;
    case '<':
        return makeToken(match('=') ? TokenType::LESS_EQUAL : TokenType::LESS);
        break;
    case '>':
        return makeToken(match('=') ? TokenType::GREATER_EQUAL : TokenType::GREATER);
        break;
    case '"': return string();
    }

    return errorToken("Unexpected character.");
}

void Scanner::skipWhitespace() {
    while(true) {
        char c = peek();
        switch(c) {
            case ' ':
            case '\r':
            case '\t':
                advance();
                break;
            case '\n':
                line++;
                advance();
                break;
            case '/':
                if(peekNext() == '/') {
                    while(peek() != '\n' && !isAtEnd()) advance();
                } else {
                    return;
                }
            default:
                return;
        }
    }
}

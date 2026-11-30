#include "token.h"
#include <format>

Token::Token(TokenType::TokenType type, std::string lexeme, Literal literal, int line) : type(type), lexeme(lexeme), literal(literal), line(line) {}

std::string Token::to_string()
{
    std::string lit_str = std::visit([](const auto &x) -> std::string
                                     {
        if constexpr (std::is_same_v<std::decay_t<decltype(x)>, std::monostate>)
            return "null";
        else
            return std::format("{}", x); },
                                     literal);

    return std::format("{} {} {}", TokenType::to_string(type), lexeme, lit_str);
}
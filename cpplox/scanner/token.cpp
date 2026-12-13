#include "token.h"

#include "lox_callable.h"

#include <format>
#include <memory>

Token::Token(TokenTypeNS::TokenType type, std::string lexeme, Object literal, int line) : type(type), literal(literal), line(line), lexeme(lexeme) {}

std::string object_to_string(const Object &object)
{
    return std::visit([](const auto &x) -> std::string
                      {
        if constexpr (std::is_same_v<std::decay_t<decltype(x)>, std::monostate>)
            return "null";
        else if constexpr (std::is_same_v<std::decay_t<decltype(x)>, std::shared_ptr<LoxCallable>>)
            return x->to_string();
        else return std::format("{}", x); },
                      object);
}

std::string Token::to_string()
{
    std::string lit_str = object_to_string(literal);

    return std::format("{} {} {}", TokenTypeNS::to_string(type), lexeme, lit_str);
}

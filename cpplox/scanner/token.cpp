#include "token.h"

#include "lox_callable.h"

#include <format>
#include <memory>

Token::Token(TokenTypeNS::TokenType type, std::string lexeme, Object literal, int line) : type(type), literal(literal), line(line), lexeme(lexeme) {}

std::string Token::to_string()
{
    std::string lit_str = std::visit([](const auto &x) -> std::string
                                     {
        if constexpr (std::is_same_v<std::decay_t<decltype(x)>, std::monostate>)
            return "null";
        else if constexpr (std::is_same_v<std::decay_t<decltype(x)>, std::shared_ptr<LoxCallable>>)
            return x->to_string();
        else return std::format("{}", x); },
                                     literal);

    return std::format("{} {} {}", TokenTypeNS::to_string(type), lexeme, lit_str);
}

std::string object_to_string(const Object &object)
{
    if (std::holds_alternative<std::string>(object))
    {
        return std::get<std::string>(object);
    }
    else if (std::holds_alternative<double>(object))
    {
        std::string text = std::format("{:.12f}", std::get<double>(object));
        while (text.find('.') != std::string::npos && (text.ends_with("0") || text.ends_with(".")))
            text.pop_back();
        return text;
    }
    else if (std::holds_alternative<bool>(object))
    {
        return std::get<bool>(object) ? "true" : "false";
    }
    return "nil";
}
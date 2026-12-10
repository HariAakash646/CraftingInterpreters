#pragma once

#include <variant>
#include <string>
#include <memory>
#include <format>

struct LoxCallable;

using Object = std::variant<std::monostate, double, std::string, bool, std::shared_ptr<LoxCallable>>;

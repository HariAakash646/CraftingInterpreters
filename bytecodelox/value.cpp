#include "value.hpp"

#include <print>

void printValue(Value value) {
    switch(value.type()) {
        case ValueType::NUMBER: std::print("{:g}", value.asNumber()); break;
        case ValueType::BOOL: std::print("{}", value.asBool()); break;
        case ValueType::NIL: std::print("nil"); break;
    }
}
bool valuesEqual(Value a, Value b) {
    if (a.type() != b.type()) return false;
    switch (a.type()) {
        case ValueType::BOOL: return a.asBool() == b.asBool();
        case ValueType::NIL: return true;
        case ValueType::NUMBER: return a.asNumber() == b.asNumber();
        default: false;
    }
}

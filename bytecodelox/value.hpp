#pragma once

#include <vector>

enum class ValueType {
    BOOL,
    NIL,
    NUMBER,
};

class Value {
public:
    Value() : type_(ValueType::NIL) {}
    explicit Value(bool b) : type_(ValueType::BOOL) { as_.boolean = b; }
    explicit Value(double n) : type_(ValueType::NUMBER) {as_.number = n; }

    ValueType type() { return type_; }
    bool isBool() { return type_ == ValueType::BOOL; }
    bool isNil() { return type_ == ValueType::NIL; }
    bool isNumber() { return type_ == ValueType::NUMBER; }

    bool asBool() { return as_.boolean; }
    double asNumber() { return as_.number; }

    bool isFalsey() { return isNil() || (isBool() && !asBool()); }

private:
    ValueType type_;
    union {
        bool boolean;
        double number;
    } as_;
};

using ValueArray = std::vector<Value>;

void printValue(Value value);
bool valuesEqual(Value a, Value b);
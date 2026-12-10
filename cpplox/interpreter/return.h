#include "lox_types.h"

struct Return
{
    Return(Object value) : value(value) {}

    Object value;
};

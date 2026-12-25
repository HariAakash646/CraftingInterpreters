#pragma once

#include <cstdint>
#include <limits>

#define DEBUG_PRINT_CODE
#define DEBUG_TRACE_EXECUTION

using CodeType = std::uint8_t;

constexpr auto CODETYPE_MAX = std::numeric_limits<CodeType>::max();

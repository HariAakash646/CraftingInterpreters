#pragma once

#include "chunk.hpp"

#include <memory>
#include <string_view>

bool compile(std::string_view source, std::unique_ptr<Chunk> &chunk);
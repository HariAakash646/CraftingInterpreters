#pragma once

#include "chunk.hpp"

#include <string_view>

void disassembleChunk(const Chunk &chunk, const std::string_view name);
std::size_t disaddembleInstruction(const Chunk &chunk, std::size_t offset);

void printValue(Value value);
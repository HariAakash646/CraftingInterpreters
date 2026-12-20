#pragma once

#include "chunk.hpp"

#include <string_view>

void disassembleChunk(const Chunk &chunk, const std::string_view name);
int disaddembleInstruction(const Chunk &chunk, int offset);

void printValue(Value value);
#pragma once

#include "token.h"
#include "runtime_error.h"

#include <string>

namespace Lox
{

    void report(int line, std::string where, std::string message);

    void error(int line, std::string message);
    void error(Token token, std::string message);

    void run(std::string source);

    void run_file(std::string path);

    void run_prompt();

    void runtime_error(const RuntimeError &error);
}


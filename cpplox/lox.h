#pragma once

#include <string>

namespace Lox
{

    void report(int line, std::string where, std::string message);

    void error(int line, std::string message);

    void run(std::string source);

    void run_file(std::string path);

    void run_prompt();
}
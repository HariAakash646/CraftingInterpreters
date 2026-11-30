#include "token.h"
#include "scanner.h"

#include <ios>
#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <cstdlib>
#include <vector>
#include <format>

namespace
{
    bool had_error = false;

    void report(int line, std::string where, std::string message)
    {
        std::cerr << std::format("[line {}] Error{}: {}\n", line, where, message);
        had_error = true;
    }

    void error(int line, std::string message)
    {
        report(line, "", message);
    }

    void run(std::string source)
    {
        Scanner scanner(source);
        std::vector<Token> tokens = scanner.scan_tokens();

        for (Token token : tokens)
        {
            std::cout << token.to_string() << "\n";
        }
    }

    void run_file(std::string path)
    {
        std::ifstream file(path, std::ios::binary | std::ios::ate);
        if (!file)
            throw std::runtime_error("Cannot open " + path);

        std::ostringstream ss;
        ss << file.rdbuf();
        run(ss.str());

        if(had_error) {
            std::exit(65);
        }
    }

    void run_prompt()
    {
        std::string line;

        std::cout << "> ";

        while (std::getline(std::cin, line))
        {
            run(line);
            had_error = false;
        }
    }
}

int main(int argc, char *argv[])
{
    if (argc > 2)
    {
        std::cout << "Usage: jlox script" << std::endl;
        return 64;
    }
    else if (argc == 2)
    {
        run_file(argv[1]);
    }
    else
    {
        run_prompt();
    }
}

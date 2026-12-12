#include "lox.h"

#include "scanner.h"
#include "parser.h"
#include "resolver.h"
#include "interpreter.h"

#include <ios>
#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <cstdlib>
#include <vector>
#include <format>

namespace Lox
{
    bool had_error = false;
    bool had_runtime_error = false;

    Interpreter interpreter = Interpreter();

    void report(int line, std::string where, std::string message)
    {
        std::cerr << std::format("[line {}] Error{}: {}\n", line, where, message);
        had_error = true;
    }

    void error(int line, std::string message)
    {
        report(line, "", message);
    }

    void error(Token token, std::string message)
    {
        if (token.type == TokenTypeNS::TokenType::EOF_TOK)
        {
            report(token.line, " at end", message);
        }
        else
        {
            report(token.line, std::format(" at'{}'", token.lexeme), message);
        }
    }

    void run(std::string source)
    {
        Scanner scanner(source);
        std::vector<Token> tokens = scanner.scan_tokens();

        Parser parser(tokens);
        auto statements = parser.parse();

        if (had_error)
            return;

        Resolver resolver{interpreter};
        resolver.resolve(statements);

        if (had_error)
            return;

        interpreter.interpret(std::move(statements));
    }

    void run_file(std::string path)
    {
        std::ifstream file(path, std::ios::binary);
        if (!file)
            throw std::runtime_error("Cannot open " + path);

        std::ostringstream ss;
        ss << file.rdbuf();

        run(ss.str());

        if (had_error)
            std::exit(65);
        if (had_runtime_error)
            std::exit(70);
    }

    void run_prompt()
    {
        std::string line;

        std::cout << "> ";

        while (std::getline(std::cin, line))
        {
            run(line);
            had_error = false;
            std::cout << "> ";
        }
    }

    void runtime_error(const RuntimeError &error)
    {
        std::cout << std::format("{}\n[line {}]\n", error.what(), error.token.line);
        had_runtime_error = true;
    }
}

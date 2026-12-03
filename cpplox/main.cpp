#include <iostream>
#include "lox.h"


int main(int argc, char *argv[])
{
    if (argc > 2)
    {
        std::cout << "Usage: ./cpplox script" << std::endl;
        return 64;
    }
    else if (argc == 2)
    {
        Lox::run_file(argv[1]);
    }
    else
    {
        Lox::run_prompt();
    }
}

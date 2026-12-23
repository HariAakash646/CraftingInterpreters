#include "chunk.hpp"
#include "debug.hpp"
#include "vm.hpp"

#include <filesystem>
#include <iostream>
#include <new>
#include <print>
#include <string>
#include <fstream>

static void repl(VM &vm) {
    std::string line;
    line.reserve(1024);

    for(;;) {
        std::print("> ");

        if(!std::getline(std::cin, line)) {
            std::print("\n");
            break;
        }
        vm.interpret(line);
    }
}

static std::string readFile(const std::filesystem::path& path) {
    std::ifstream in(path, std::ios::binary);
    if (!in) {
        std::println(stderr, "Could not open file {}.", path.string());
        exit(74);
    }

    try {
        std::string buffer(std::filesystem::file_size(path), '\0');
        in.read(buffer.data(), buffer.size());
        return buffer;
    }
    catch (const std::bad_alloc&) {
        std::println(stderr, "Could not read file \"{}\".", path.string());
        exit(74);
    }
}

static void runFile(VM &vm, const std::filesystem::path& path) {

    std::string source = readFile(path);
    InterpretResult result = vm.interpret(source);

    if(result == InterpretResult::INTERPRET_COMPILE_ERROR) exit(65);
    if(result == InterpretResult::INTERPRET_RUNTIME_ERROR) exit(70);

}

int main(int argc, const char* argv[]) {
    VM vm{};
    if(argc == 1) {
        repl(vm);
    } else if(argc == 2) {
        runFile(vm, argv[1]);
    } else {
        std::println(stderr, "Usage: clox [path]\n");
    }

    return 0;
}
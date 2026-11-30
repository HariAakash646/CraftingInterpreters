#pragma once

#include "token.h"
#include <vector>
#include <string>

class Scanner {
private:
    std::string source;
    std::vector<Token> tokens;
    int start = 0;
    int current = 0;
    int line = 0;

    void scan_token();

public:
    Scanner(std::string source);

    std::vector<Token> scan_tokens();
    bool is_at_end();
    
};
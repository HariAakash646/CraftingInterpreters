#include "scanner.h"
#include "token_type.h"

Scanner::Scanner(std::string source) : source(source)
{
}

std::vector<Token> Scanner::scan_tokens()
{
    while (!is_at_end())
    {
        start = current;
        scan_token();
    }

    tokens.push_back(Token(TokenType::TokenType::EOF_TOK, "", std::monostate{}, line));
    return tokens;
}
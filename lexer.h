#pragma once
#include <string>
#include <vector>
#include "token.h"

class Lexer {
public:
    explicit Lexer(const std::string& src);
    std::vector<Token> tokenize();

private:
    const std::string src;
    size_t pos = 0;
    char peek() const;
    char get();
    void skipWhitespace();
    Token readNumber();
    Token readIdentifierOrKeyword();
};

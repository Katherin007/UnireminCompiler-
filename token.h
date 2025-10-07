#pragma once
#include <string>

enum class TokenType {
    LET,
    IDENTIFIER,
    NUMBER,
    ASSIGN,
    PLUS,
    MINUS,
    MUL,
    DIV,
    LPAREN,
    RPAREN,
    SEMICOLON,
    END,
    UNKNOWN
};

struct Token {
    TokenType type;
    std::string lexeme;
    Token(TokenType t = TokenType::UNKNOWN, const std::string& s = "")
        : type(t), lexeme(s) {}
};

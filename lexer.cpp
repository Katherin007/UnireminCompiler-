#include "lexer.h"
#include <cctype>

Lexer::Lexer(const std::string& s) : src(s), pos(0) {}

char Lexer::peek() const {
    if (pos >= src.size()) return '\0';
    return src[pos];
}

char Lexer::get() {
    if (pos >= src.size()) return '\0';
    return src[pos++];
}

void Lexer::skipWhitespace() {
    while (std::isspace((unsigned char)peek())) get();
}

Token Lexer::readNumber() {
    size_t start = pos;
    while (std::isdigit((unsigned char)peek())) get();
    return Token(TokenType::NUMBER, src.substr(start, pos - start));
}

Token Lexer::readIdentifierOrKeyword() {
    size_t start = pos;
    while (std::isalnum((unsigned char)peek()) || peek() == '_') get();
    std::string text = src.substr(start, pos - start);
    if (text == "let") return Token(TokenType::LET, text);
    return Token(TokenType::IDENTIFIER, text);
}

std::vector<Token> Lexer::tokenize() {
    std::vector<Token> tokens;
    while (true) {
        skipWhitespace();
        char c = peek();
        if (c == '\0') {
            tokens.emplace_back(TokenType::END, "");
            break;
        }
        if (std::isalpha((unsigned char)c) || c == '_') {
            tokens.push_back(readIdentifierOrKeyword());
            continue;
        }
        if (std::isdigit((unsigned char)c)) {
            tokens.push_back(readNumber());
            continue;
        }
        get();
        switch (c) {
            case '=': tokens.emplace_back(TokenType::ASSIGN, "="); break;
            case '+': tokens.emplace_back(TokenType::PLUS, "+"); break;
            case '-': tokens.emplace_back(TokenType::MINUS, "-"); break;
            case '*': tokens.emplace_back(TokenType::MUL, "*"); break;
            case '/': tokens.emplace_back(TokenType::DIV, "/"); break;
            case '(':
                tokens.emplace_back(TokenType::LPAREN, "("); break;
            case ')':
                tokens.emplace_back(TokenType::RPAREN, ")"); break;
            case ';':
                tokens.emplace_back(TokenType::SEMICOLON, ";"); break;
            default:
                tokens.emplace_back(TokenType::UNKNOWN, std::string(1, c));
        }
    }
    return tokens;
}

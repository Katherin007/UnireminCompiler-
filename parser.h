#pragma once
#include "lexer.h"
#include <memory>
#include <sstream>

struct Node {
    std::string value;
    std::shared_ptr<Node> left;
    std::shared_ptr<Node> right;
    Node(std::string val) : value(val), left(nullptr), right(nullptr) {}
};

class Parser {
public:
    explicit Parser(const std::vector<Token>& tokens);
    std::shared_ptr<Node> parse();
    std::string toString(std::shared_ptr<Node> node, int indent = 0);

private:
    const std::vector<Token>& tokens;
    size_t pos;

    std::shared_ptr<Node> parseStatement();
    std::shared_ptr<Node> parseExpression();
    std::shared_ptr<Node> parseTerm();
    std::shared_ptr<Node> parseFactor();

    Token peek();
    Token get();
};


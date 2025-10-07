#include "parser.h"

Parser::Parser(const std::vector<Token>& t) : tokens(t), pos(0) {}

Token Parser::peek() {
    if (pos < tokens.size()) return tokens[pos];
    return Token(TokenType::END, "");
}

Token Parser::get() {
    if (pos < tokens.size()) return tokens[pos++];
    return Token(TokenType::END, "");
}

std::shared_ptr<Node> Parser::parse() {
    return parseStatement();
}

// Maneja: let x = expresión  |  x = expresión  |  expresión
std::shared_ptr<Node> Parser::parseStatement() {
    if (peek().type == TokenType::LET) {
        get(); // consume 'let'
        Token id = get();
        if (id.type != TokenType::IDENTIFIER)
            return std::make_shared<Node>("Error: falta identificador");

        Token eq = get();
        if (eq.type != TokenType::ASSIGN)
            return std::make_shared<Node>("Error: falta '='");

        auto expr = parseExpression();
        auto assignNode = std::make_shared<Node>("=");
        assignNode->left = std::make_shared<Node>(id.lexeme);
        assignNode->right = expr;
        return assignNode;
    }

    // Si no hay 'let', revisa si hay asignación simple o expresión
    if (peek().type == TokenType::IDENTIFIER) {
        Token id = peek();
        if (pos + 1 < tokens.size() && tokens[pos + 1].type == TokenType::ASSIGN) {
            get(); // consume id
            get(); // consume '='
            auto expr = parseExpression();
            auto assignNode = std::make_shared<Node>("=");
            assignNode->left = std::make_shared<Node>(id.lexeme);
            assignNode->right = expr;
            return assignNode;
        }
    }

    return parseExpression();
}

std::shared_ptr<Node> Parser::parseExpression() {
    auto node = parseTerm();
    while (peek().type == TokenType::PLUS || peek().type == TokenType::MINUS) {
        std::string op = peek().lexeme;
        get();
        auto right = parseTerm();
        auto newNode = std::make_shared<Node>(op);
        newNode->left = node;
        newNode->right = right;
        node = newNode;
    }
    return node;
}

std::shared_ptr<Node> Parser::parseTerm() {
    auto node = parseFactor();
    while (peek().type == TokenType::MUL || peek().type == TokenType::DIV) {
        std::string op = peek().lexeme;
        get();
        auto right = parseFactor();
        auto newNode = std::make_shared<Node>(op);
        newNode->left = node;
        newNode->right = right;
        node = newNode;
    }
    return node;
}

std::shared_ptr<Node> Parser::parseFactor() {
    Token t = get();
    if (t.type == TokenType::NUMBER || t.type == TokenType::IDENTIFIER) {
        return std::make_shared<Node>(t.lexeme);
    }
    if (t.type == TokenType::LPAREN) {
        auto node = parseExpression();
        if (peek().type == TokenType::RPAREN) get(); // consumir ')'
        return node;
    }
    return std::make_shared<Node>("?");
}

std::string Parser::toString(std::shared_ptr<Node> node, int indent) {
    if (!node) return "";
    std::ostringstream out;
    out << std::string(indent, ' ') << node->value << "\n";
    if (node->left) out << toString(node->left, indent + 4);
    if (node->right) out << toString(node->right, indent + 4);
    return out.str();
}


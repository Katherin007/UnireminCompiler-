#include <iostream>
#include <sstream>
#include "lexer.h"
#include "parser.h"
#include "semantic.h"

std::string tokenTypeToString(TokenType t) {
    switch (t) {
        case TokenType::LET: return "declare: let";
        case TokenType::IDENTIFIER: return "identificador";
        case TokenType::NUMBER: return "number";
        case TokenType::ASSIGN: return "operador: =";
        case TokenType::PLUS: return "operador: +";
        case TokenType::MINUS: return "operador: -";
        case TokenType::MUL: return "operador: *";
        case TokenType::DIV: return "operador: /";
        case TokenType::LPAREN: return "(";
        case TokenType::RPAREN: return ")";
        default: return "UNKNOWN";
    }
}



int main() {
    std::ostringstream input;
    std::string line;
    while (std::getline(std::cin, line)) {
        input << line << "\n";
    }

    bool lexicoOK = true;
    bool sintacticoOK = true;
    bool semanticoOK = true;

    // === LEXICO ===
    Lexer lexer(input.str());
    auto tokens = lexer.tokenize();

    std::cout << "=== LEXICO ===\n";
    for (const auto& t : tokens) {
        if (t.type == TokenType::END) break;
        std::cout << "[" << tokenTypeToString(t.type) << "]: " << t.lexeme << "\n";
        if (t.type == TokenType::UNKNOWN) lexicoOK = false;
    }

    // === SINTACTICO ===
    Parser parser(tokens);
    auto tree = parser.parse();

    std::cout << "=== SINTACTICO ===\n";
    std::string sintTree = parser.toString(tree);
    std::cout << sintTree;
    if (sintTree.find("?") != std::string::npos)
        sintacticoOK = false;

    // === SEMANTICO ===
    SemanticAnalyzer semantic;
    std::string sem = semantic.analyze(tree);
    std::cout << "=== SEMANTICO ===\n";
    std::cout << sem;
    if (sem.find("Error") != std::string::npos)
        semanticoOK = false;

    // === VALIDACIONES ===
    std::cout << "=== VALIDACIONES ===\n";
    std::cout << "Léxico: " << (lexicoOK ? "✅ Correcto" : "❌ Con errores") << "\n";
    std::cout << "Sintáctico: " << (sintacticoOK ? "✅ Correcto" : "❌ Con errores") << "\n";
    std::cout << "Semántico: " << (semanticoOK ? "✅ Correcto" : "❌ Con errores") << "\n";
}








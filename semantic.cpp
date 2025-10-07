#include "semantic.h"
#include <cctype>

bool SemanticAnalyzer::isNumber(const std::string& s) {
    for (char c : s)
        if (!isdigit(c)) return false;
    return true;
}

std::string SemanticAnalyzer::analyze(std::shared_ptr<Node> root) {
    // Limpiamos errores y analizamos desde la raíz
    errors.str("");
    errors.clear();

    if (root)
        checkNode(root);

    if (errors.str().empty())
        return "✔️ No se encontraron errores semánticos.\n";
    else
        return errors.str();
}

void SemanticAnalyzer::checkNode(std::shared_ptr<Node> node) {
    if (!node) return;

    // Caso: asignación (ejemplo: x = 2 + 3)
    if (node->value == "=" && node->left && node->right) {
        std::string varName = node->left->value;

        // Evaluamos la parte derecha antes de declarar
        checkNode(node->right);

        // Registrar variable como declarada
        declaredVars.insert(varName);
        return;
    }

    // Caso: identificador
    if (node->value.size() == 1 && isalpha(node->value[0])) {
        // Si la variable no fue declarada antes, error
        if (declaredVars.find(node->value) == declaredVars.end()) {
            errors << "❌ Error: variable no declarada '" << node->value << "'.\n";
        }
        return;
    }

    // Recursión sobre hijos
    checkNode(node->left);
    checkNode(node->right);
}





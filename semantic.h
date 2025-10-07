#ifndef SEMANTIC_H
#define SEMANTIC_H

#include <string>
#include <unordered_set>
#include <memory>
#include <sstream>
#include "parser.h"

class SemanticAnalyzer {
public:
    SemanticAnalyzer() = default;

    std::string analyze(std::shared_ptr<Node> root);

private:
    std::unordered_set<std::string> declaredVars;
    std::ostringstream errors;

    void checkNode(std::shared_ptr<Node> node);
    bool isNumber(const std::string& s);
};

#endif


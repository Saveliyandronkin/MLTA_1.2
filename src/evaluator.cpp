#include "evaluator.h"

bool evaluate(ExprNode* node, const std::map<char, bool>& vars) {
    if (!node) return false;
    
    switch (node->type) {
        case NODE_VARIABLE: {
            auto it = vars.find(node->variable);
            if (it == vars.end()) {
                return false;
            }
            return it->second;
        }
        case NODE_NOT:
            return !evaluate(node->left, vars);
        case NODE_AND:
            return evaluate(node->left, vars) && evaluate(node->right, vars);
        case NODE_OR:
            return evaluate(node->left, vars) || evaluate(node->right, vars);
        case NODE_XOR:
            return evaluate(node->left, vars) != evaluate(node->right, vars);
        case NODE_IMPLIES:
            return !evaluate(node->left, vars) || evaluate(node->right, vars);
        case NODE_EQUIV:
            return evaluate(node->left, vars) == evaluate(node->right, vars);
        default:
            return false;
    }
}

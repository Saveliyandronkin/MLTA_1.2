#include "variable_extractor.h"
#include <set>
#include <algorithm>

void collectVariables(ExprNode* node, std::set<char>& vars) {
    if (!node) return;
    
    if (node->type == NODE_VARIABLE) {
        vars.insert(node->variable);
    } else {
        collectVariables(node->left, vars);
        collectVariables(node->right, vars);
    }
}

std::vector<char> extractVariables(ExprNode* root) {
    std::set<char> varsSet;
    collectVariables(root, varsSet);
    
    std::vector<char> vars(varsSet.begin(), varsSet.end());
    std::sort(vars.begin(), vars.end());
    return vars;
}

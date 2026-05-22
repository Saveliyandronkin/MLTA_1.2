#include "ast.h"

void deleteAST(ExprNode* node) {
    if (!node) return;
    deleteAST(node->left);
    deleteAST(node->right);
    delete node;
}

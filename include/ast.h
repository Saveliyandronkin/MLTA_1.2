#ifndef AST_H
#define AST_H

enum NodeType {
    NODE_VARIABLE,
    NODE_NOT,
    NODE_AND,
    NODE_OR,
    NODE_XOR,
    NODE_IMPLIES,
    NODE_EQUIV
};

struct ExprNode {
    NodeType type;
    ExprNode* left;
    ExprNode* right;
    char variable;  // для NODE_VARIABLE
    
    ExprNode() : type(NODE_VARIABLE), left(nullptr), right(nullptr), variable('\0') {}
    ExprNode(NodeType t) : type(t), left(nullptr), right(nullptr), variable('\0') {}
    ExprNode(char var) : type(NODE_VARIABLE), left(nullptr), right(nullptr), variable(var) {}
};

void deleteAST(ExprNode* node);

#endif

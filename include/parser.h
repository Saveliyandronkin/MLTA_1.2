#ifndef PARSER_H
#define PARSER_H

#include <vector>
#include "token.h"
#include "ast.h"

class Parser {
private:
    std::vector<Token> tokens;
    size_t currentPos;
    
    Token current() const;
    void advance();
    void match(TokenType expected);
    bool isBinaryOperator(TokenType type) const;
    
    ExprNode* parseExpression();      // самый низкий приоритет: эквивалентность
    ExprNode* parseEquivalence();     // <->
    ExprNode* parseImplication();     // ->
    ExprNode* parseDisjunction();     // |
    ExprNode* parseXor();             // ^
    ExprNode* parseConjunction();     // &
    ExprNode* parseUnary();           // ! и ( ... )
    ExprNode* parsePrimary();         // переменная или выражение в скобках
    
public:
    Parser(const std::vector<Token>& tokens);
    ExprNode* parse();
};

#endif

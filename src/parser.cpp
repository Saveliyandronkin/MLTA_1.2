#include "parser.h"
#include <stdexcept>
#include <set>

Parser::Parser(const std::vector<Token>& tokens) : tokens(tokens), currentPos(0) {}

Token Parser::current() const {
    if (currentPos >= tokens.size()) {
        Token end;
        end.type = TOKEN_END;
        return end;
    }
    return tokens[currentPos];
}

void Parser::advance() {
    if (currentPos < tokens.size()) {
        currentPos++;
    }
}

void Parser::match(TokenType expected) {
    if (current().type == expected) {
        advance();
    } else {
        throw std::runtime_error("Синтаксическая ошибка: ожидается другой токен");
    }
}

bool Parser::isBinaryOperator(TokenType type) const {
    return type == TOKEN_OPERATOR;
}

ExprNode* Parser::parse() {
    if (tokens.empty()) {
        throw std::runtime_error("Пустая формула");
    }
    
    // Проверяем, есть ли хоть одна переменная в токенах
    bool hasVariable = false;
    for (const auto& token : tokens) {
        if (token.type == TOKEN_VARIABLE) {
            hasVariable = true;
            break;
        }
    }
    
    if (!hasVariable) {
        throw std::runtime_error("Формула не содержит переменных. Используйте буквы a-z или A-Z для переменных");
    }
    
    ExprNode* result = parseExpression();
    if (current().type != TOKEN_END) {
        throw std::runtime_error("Синтаксическая ошибка: лишние символы в конце формулы");
    }
    return result;
}

// Приоритеты (от низшего к высшему):
// <->
// ->
// |
// ^
// &
// !
// ()

ExprNode* Parser::parseExpression() {
    // Эквивалентность имеет самый низкий приоритет
    ExprNode* left = parseEquivalence();
    
    while (current().type == TOKEN_OPERATOR && current().op == OP_EQUIV) {
        Token op = current();
        advance();
        ExprNode* right = parseEquivalence();
        
        ExprNode* node = new ExprNode(NODE_EQUIV);
        node->left = left;
        node->right = right;
        left = node;
    }
    
    return left;
}

ExprNode* Parser::parseEquivalence() {
    ExprNode* left = parseImplication();
    
    while (current().type == TOKEN_OPERATOR && current().op == OP_IMPLIES) {
        Token op = current();
        advance();
        ExprNode* right = parseImplication();
        
        ExprNode* node = new ExprNode(NODE_IMPLIES);
        node->left = left;
        node->right = right;
        left = node;
    }
    
    return left;
}

ExprNode* Parser::parseImplication() {
    ExprNode* left = parseDisjunction();
    
    while (current().type == TOKEN_OPERATOR && current().op == OP_OR) {
        Token op = current();
        advance();
        ExprNode* right = parseDisjunction();
        
        ExprNode* node = new ExprNode(NODE_OR);
        node->left = left;
        node->right = right;
        left = node;
    }
    
    return left;
}

ExprNode* Parser::parseDisjunction() {
    ExprNode* left = parseXor();
    
    while (current().type == TOKEN_OPERATOR && current().op == OP_XOR) {
        Token op = current();
        advance();
        ExprNode* right = parseXor();
        
        ExprNode* node = new ExprNode(NODE_XOR);
        node->left = left;
        node->right = right;
        left = node;
    }
    
    return left;
}

ExprNode* Parser::parseXor() {
    ExprNode* left = parseConjunction();
    
    while (current().type == TOKEN_OPERATOR && current().op == OP_AND) {
        Token op = current();
        advance();
        ExprNode* right = parseConjunction();
        
        ExprNode* node = new ExprNode(NODE_AND);
        node->left = left;
        node->right = right;
        left = node;
    }
    
    return left;
}

ExprNode* Parser::parseConjunction() {
    return parseUnary();
}

ExprNode* Parser::parseUnary() {
    if (current().type == TOKEN_OPERATOR && current().op == OP_NOT) {
        advance();
        ExprNode* node = new ExprNode(NODE_NOT);
        node->left = parseUnary();
        return node;
    }
    
    return parsePrimary();
}

ExprNode* Parser::parsePrimary() {
    if (current().type == TOKEN_VARIABLE) {
        char var = current().variable;
        advance();
        return new ExprNode(var);
    }
    else if (current().type == TOKEN_LPAREN) {
        advance();
        ExprNode* expr = parseExpression();
        match(TOKEN_RPAREN);
        return expr;
    }
    else {
        throw std::runtime_error("Синтаксическая ошибка: ожидается переменная или '('");
    }
}

#ifndef TOKEN_H
#define TOKEN_H

#include <string>

enum TokenType {
    TOKEN_VARIABLE,   // буква (A-Z, a-z)
    TOKEN_OPERATOR,   // ! & | ^ -> <->
    TOKEN_LPAREN,     // (
    TOKEN_RPAREN,     // )
    TOKEN_END,        // конец строки
    TOKEN_ERROR       // ошибочный токен
};

enum Operator {
    OP_NOT,      // !
    OP_AND,      // &
    OP_OR,       // |
    OP_XOR,      // ^
    OP_IMPLIES,  // ->
    OP_EQUIV     // <->
};

struct Token {
    TokenType type;
    Operator op;        // для TOKEN_OPERATOR
    char variable;      // для TOKEN_VARIABLE
    std::string errorMsg; // для TOKEN_ERROR
    
    Token() : type(TOKEN_END), op(OP_AND), variable('\0') {}
    Token(TokenType t) : type(t), op(OP_AND), variable('\0') {}
    Token(char var) : type(TOKEN_VARIABLE), op(OP_AND), variable(var) {}
    Token(Operator o) : type(TOKEN_OPERATOR), op(o), variable('\0') {}
    Token(const std::string& error) : type(TOKEN_ERROR), op(OP_AND), variable('\0'), errorMsg(error) {}
};

#endif

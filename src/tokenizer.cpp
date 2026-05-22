#include "tokenizer.h"
#include <cctype>

std::vector<Token> tokenize(const std::string& input) {
    std::vector<Token> tokens;
    size_t i = 0;
    
    while (i < input.length()) {
        char c = input[i];
        
        // Пропускаем пробелы
        if (std::isspace(c)) {
            i++;
            continue;
        }
        
        // Переменные или ключевые слова
        if (std::isalpha(c)) {
            std::string word;
            while (i < input.length() && std::isalpha(input[i])) {
                word += input[i];
                i++;
            }
            
            // Проверка на ключевые слова true/false
            if (word == "true" || word == "True" || word == "TRUE" ||
                word == "false" || word == "False" || word == "FALSE") {
                // Выдаём понятную ошибку
                tokens.push_back(Token("Константы 'true'/'false' не поддерживаются. "
                                       "Используйте переменные (одиночные буквы a-z)"));
                continue;
            }
            
            // Одиночная буква - переменная
            if (word.length() == 1) {
                tokens.push_back(Token(word[0]));
            } else {
                // Многосимвольное слово - ошибка
                tokens.push_back(Token("Недопустимое имя переменной: '" + word + 
                                       "'. Используйте одиночные латинские буквы (a-z, A-Z)"));
            }
            continue;
        }
        
        // Операторы
        switch (c) {
            case '!':
                tokens.push_back(Token(OP_NOT));
                i++;
                continue;
            case '&':
                tokens.push_back(Token(OP_AND));
                i++;
                continue;
            case '|':
                tokens.push_back(Token(OP_OR));
                i++;
                continue;
            case '^':
                tokens.push_back(Token(OP_XOR));
                i++;
                continue;
            case '(':
                tokens.push_back(Token(TOKEN_LPAREN));
                i++;
                continue;
            case ')':
                tokens.push_back(Token(TOKEN_RPAREN));
                i++;
                continue;
            case '-':
                // Проверяем стрелку ->
                if (i + 1 < input.length() && input[i + 1] == '>') {
                    tokens.push_back(Token(OP_IMPLIES));
                    i += 2;
                    continue;
                }
                tokens.push_back(Token("Неизвестный оператор: '-'"));
                i++;
                continue;
            case '<':
                // Проверяем стрелку <->
                if (i + 2 < input.length() && input[i + 1] == '-' && input[i + 2] == '>') {
                    tokens.push_back(Token(OP_EQUIV));
                    i += 3;
                    continue;
                }
                tokens.push_back(Token("Неизвестный оператор: '<'"));
                i++;
                continue;
            default:
                tokens.push_back(Token(std::string("Недопустимый символ: '") + c + "'"));
                i++;
                continue;
        }
    }
    
    tokens.push_back(Token(TOKEN_END));
    return tokens;
}

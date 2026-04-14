#pragma once
#include <string>
#include <vector>

enum class TokenType {
    STRING,
    COMMA,
    NEWLINE,
    END_OF_FILE
};

struct Token {
    TokenType type;
    std::string value;
};

class Lexer {
public:
    Lexer(const std::string& source);
    std::vector<Token> tokenize();

private:
    std::string source;
    size_t pos;
    
    char peek();
    char advance();
    bool isAtEnd();
};

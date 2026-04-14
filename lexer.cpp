#include "lexer.h"

Lexer::Lexer(const std::string& source) : source(source), pos(0) {}

char Lexer::peek() {
    if (isAtEnd()) return '\0';
    return source[pos];
}

char Lexer::advance() {
    if (isAtEnd()) return '\0';
    return source[pos++];
}

bool Lexer::isAtEnd() {
    return pos >= source.length();
}

std::vector<Token> Lexer::tokenize() {
    std::vector<Token> tokens;
    
    while (!isAtEnd()) {
        char c = peek();
        
        if (c == ',') {
            tokens.push_back({TokenType::COMMA, ","});
            advance();
        } else if (c == '\n') {
            tokens.push_back({TokenType::NEWLINE, "\n"});
            advance();
        } else if (c == '\r') {
            advance(); // Ignore carriage return for simplicity
        } else {
            // Read a string until comma, newline, or EOF, respecting quotes!
            std::string value = "";
            bool insideQuotes = false;
            
            while (!isAtEnd()) {
                char nextChar = peek();
                if (nextChar == '"') {
                    insideQuotes = !insideQuotes; // Toggle flip
                    advance(); // Consume quote without adding it to value
                } else if (!insideQuotes && (nextChar == ',' || nextChar == '\n' || nextChar == '\r')) {
                    break; // Stop string extraction at delimiter if outside quotes
                } else {
                    value += advance(); // Keep building the string
                }
            }
            tokens.push_back({TokenType::STRING, value});
        }
    }
    
    tokens.push_back({TokenType::END_OF_FILE, ""});
    return tokens;
}

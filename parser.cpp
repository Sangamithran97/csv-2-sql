#include "parser.h"

Parser::Parser(const std::vector<Token>& tokens) : tokens(tokens) {}

std::vector<std::vector<std::string>> Parser::parse() {
    std::vector<std::vector<std::string>> rows;
    std::vector<std::string> currentRow;
    
    std::string currentVal = "";
    
    for (size_t i = 0; i < tokens.size(); i++) {
        Token t = tokens[i];
        if (t.type == TokenType::STRING) {
            currentVal = t.value;
        } else if (t.type == TokenType::COMMA) {
            currentRow.push_back(currentVal);
            currentVal = ""; // Reset for next field
        } else if (t.type == TokenType::NEWLINE) {
            currentRow.push_back(currentVal);
            rows.push_back(currentRow);
            currentRow.clear();
            currentVal = ""; // Reset for next line
        } else if (t.type == TokenType::END_OF_FILE) {
            // Push remaining values if the file doesn't end with a newline
            if (!currentVal.empty() || !currentRow.empty()) {
                currentRow.push_back(currentVal);
                rows.push_back(currentRow);
            }
        }
    }
    return rows;
}

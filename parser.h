#pragma once
#include <vector>
#include <string>
#include "lexer.h"

class Parser {
public:
    Parser(const std::vector<Token>& tokens);
    std::vector<std::vector<std::string>> parse();

private:
    std::vector<Token> tokens;
};

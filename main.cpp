#include <iostream>
#include <fstream>
#include <sstream>
#include "lexer.h"
#include "parser.h"
#include "codegen.h"

int main(int argc, char* argv[]) {
    // Basic argument check
    if (argc < 4) {
        std::cerr << "Usage: csv_to_sql <input.csv> <table_name> <output.sql>\n";
        return 1;
    }

    std::string inputFile = argv[1];
    std::string tableName = argv[2];
    std::string outputFile = argv[3];

    // Read input file
    std::ifstream in(inputFile);
    if (!in.is_open()) {
        std::cerr << "Failed to open input file.\n";
        return 1;
    }
    
    std::stringstream buffer;
    buffer << in.rdbuf();
    std::string source = buffer.str();
    in.close();

    // 1. Lexing phase
    Lexer lexer(source);
    std::vector<Token> tokens = lexer.tokenize();

    // 2. Parsing phase
    Parser parser(tokens);
    std::vector<std::vector<std::string>> parsedData = parser.parse();

    // 3. Codegen phase
    Codegen codegen(parsedData, tableName);
    std::string sqlOutput = codegen.generate();

    // Write output file
    std::ofstream out(outputFile);
    if (!out.is_open()) {
        std::cerr << "Failed to open output file.\n";
        return 1;
    }
    
    out << sqlOutput;
    out.close();

    std::cout << "Successfully generated " << outputFile << "\n";
    return 0;
}

#pragma once
#include <vector>
#include <string>

class Codegen {
public:
    Codegen(const std::vector<std::vector<std::string>>& data, const std::string& tableName);
    std::string generate();

private:
    std::vector<std::vector<std::string>> data;
    std::string tableName;
    
    bool isNumber(const std::string& str);
};

#include "codegen.h"
#include <sstream>
#include <cctype>

Codegen::Codegen(const std::vector<std::vector<std::string>>& data, const std::string& tableName) 
    : data(data), tableName(tableName) {}

bool Codegen::isNumber(const std::string& str) {
    if (str.empty()) return false;
    for (char c : str) {
        if (!std::isdigit(c)) return false;
    }
    return true;
}

std::string Codegen::generate() {
    std::stringstream sql;
    
    if (data.size() < 2) return ""; // Need at least header + 1 row
    
    std::vector<std::string> headers = data[0];
    std::vector<bool> columnIsNumber(headers.size(), false);
    
    if (data.size() > 1) {
        // Infer types based on the first data row by peeking at it
        const auto& firstDataRow = data[1];
        for (size_t i = 0; i < headers.size(); i++) {
            if (i < firstDataRow.size() && isNumber(firstDataRow[i])) {
                columnIsNumber[i] = true;
            }
        }
    }
    
    // 1. Generate CREATE TABLE statement
    sql << "CREATE TABLE " << tableName << " (\n";
    for (size_t i = 0; i < headers.size(); i++) {
        sql << "    " << headers[i] << " ";
        if (columnIsNumber[i]) sql << "INT";
        else sql << "VARCHAR(255)";
        
        if (i < headers.size() - 1) sql << ",";
        sql << "\n";
    }
    sql << ");\n\n";

    // 2. Setup the target columns string for the inserts
    std::string columns = "(";
    for (size_t i = 0; i < headers.size(); i++) {
        columns += headers[i];
        if (i < headers.size() - 1) columns += ", ";
    }
    columns += ")";
    
    // 3. Output standard INSERT statements for every data row
    for (size_t i = 1; i < data.size(); i++) {
        sql << "INSERT INTO " << tableName << " " << columns << " VALUES (";
        
        const auto& row = data[i];
        for (size_t j = 0; j < headers.size(); j++) {
            std::string val = "";
            if (j < row.size()) {
                val = row[j];
            }
            
            if (columnIsNumber[j]) {
                // Do not add quotes for integer numeric values
                sql << (val.empty() ? "NULL" : val);
            } else {
                // Escape single quotes inside values for varchar
                std::string escapedVal = "";
                for (char c : val) {
                    if (c == '\'') escapedVal += "''";
                    else escapedVal += c;
                }
                sql << "'" << escapedVal << "'";
            }
            
            if (j < headers.size() - 1) sql << ", ";
        }
        sql << ");\n";
    }
    
    return sql.str();
}

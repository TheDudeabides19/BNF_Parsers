#pragma once
#include <string>
#include <unordered_map>

struct SymbolInfo {
    bool declared = false;
    int value = 0; // (optional) if you later evaluate expressions
};

class SymbolTable {
public:
    bool declare(const std::string& name);      // returns false if redeclared
    bool isDeclared(const std::string& name) const;
private:
    std::unordered_map<std::string, SymbolInfo> table_;
};

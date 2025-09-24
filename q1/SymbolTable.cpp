#include "SymbolTable.h"

bool SymbolTable::declare(const std::string& name) {
    auto& entry = table_[name];
    if (entry.declared) return false;
    entry.declared = true;
    return true;
}

bool SymbolTable::isDeclared(const std::string& name) const {
    auto it = table_.find(name);
    return it != table_.end() && it->second.declared;
}

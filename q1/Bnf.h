#pragma once
#include "Lex.h"
#include "SymbolTable.h"

class Parser {
public:
    explicit Parser(Lexer& lex): lex_(lex) {}
    void program();
private:
    Lexer& lex_;
    SymbolTable sym_;

    void stmt();
    void assignment();
    void declaration();

    void expr();
    void term();
    void factor();

    // helpers
    Tok expect(Token t, const char* msg);
    bool accept(Token t);
};

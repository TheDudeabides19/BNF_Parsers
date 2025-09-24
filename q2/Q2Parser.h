#pragma once
#include "Q2Tokenizer.h"

class Q2Parser {
public:
    explicit Q2Parser(Q2Lexer& L): L_(L) {}
    bool S();           // accept whole string
private:
    Q2Lexer& L_;
    bool A(); bool B(); bool C();
    bool accept(Q2Tok t);
};

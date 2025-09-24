#include "Q2Parser.h"

bool Q2Parser::accept(Q2Tok t){
    if (L_.peek().type==t){ L_.next(); return true; }
    return false;
}

// A -> a A | a   (i.e., one or more 'a')
bool Q2Parser::A(){
    if (!accept(Q2Tok::A)) return false;
    while (accept(Q2Tok::A)) {}
    return true;
}

// B -> b B | b   (one or more 'b')
bool Q2Parser::B(){
    if (!accept(Q2Tok::B)) return false;
    while (accept(Q2Tok::B)) {}
    return true;
}

// C -> c
bool Q2Parser::C(){ return accept(Q2Tok::C); }

// S -> A C B | A
bool Q2Parser::S(){
    Q2Lexer save = L_;                        // try A C B first
    if (A() && C() && B()) return L_.peek().type==Q2Tok::ENDFILE;
    L_ = save;                                // backtrack, try just A
    if (A()) return L_.peek().type==Q2Tok::ENDFILE;
    return false;
}

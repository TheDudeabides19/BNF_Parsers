#include <fstream>
#include <iostream>
#include "Globals.h"
#include "Lex.h"
#include "Bnf.h"

int main(){
    g_filename = "prg.in";              // default input file name for Q1
    std::ifstream fin(g_filename);
    if (!fin) {
        std::cerr << "Cannot open " << g_filename << "\n";
        return 1;
    }
    Lexer L(fin);
    Parser P(L);
    P.program();
    return 0;
}

#include <fstream>
#include <iostream>
#include <string>
#include "Q2Tokenizer.h"
#include "Q2Parser.h"
#include "Globals.h"

#ifdef _WIN32
#include <windows.h>
// If the linker expects WinMain (GUI), forward it to our console main().
extern "C" int main();
int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int) { return main(); }
#endif


int main(){
    g_filename = "prg3.in";
    std::ifstream fin(g_filename);
    if (!fin){ std::cerr << "Cannot open " << g_filename << "\n"; return 1; }
    std::string line; int lineno = 1;
    while (std::getline(fin, line)){
        Q2Lexer L(line);
        Q2Parser P(L);
        bool ok = P.S();
        std::cout << "Line " << lineno << ": " << line << " -> " << (ok ? "ACCEPT" : "REJECT") << std::endl;
        lineno++;
    }
    return 0;
}

#pragma once
#include <string>
#include <cctype>
#include <istream>
#include "Globals.h"

enum class Token {
    INT, IDENT, NUMBER,
    ASSIGN, PLUS, MINUS, TIMES, DIV,
    LPAREN, RPAREN, COMMA, SEMI,
    END, UNKNOWN
};

struct Tok {
    Token type;
    std::string lexeme;
};

class Lexer {
public:
    explicit Lexer(std::istream& in): in_(in), c_(' '){}
    Tok next();
    Tok peek();
private:
    std::istream& in_;
    int c_;
    Tok cached_{Token::UNKNOWN, ""};
    bool hasCache_ = false;

    void skipSpaces();
    Tok identOrKeyword();
    Tok number();
};

const char* tokenName(Token t);
void printToken(const Tok& t);

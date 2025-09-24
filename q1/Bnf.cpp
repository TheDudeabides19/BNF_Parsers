#include "Bnf.h"
#include "Globals.h"
#include <iostream>

Tok Parser::expect(Token t, const char* msg){
    Tok k = lex_.next();
    if (k.type != t) {
        std::string got = tokenName(k.type);
        errMsg(std::string(msg) + " (got " + got + ")");
    }
    return k;
}

bool Parser::accept(Token t){
    if (lex_.peek().type==t){ lex_.next(); return true; }
    return false;
}

void Parser::program(){
    if (lex_.peek().type==Token::END) { std::cout << "Parse OK\n"; return; }
    stmt();
    while (lex_.peek().type!=Token::END){
        stmt();
    }
    std::cout << "Parse OK" << std::endl;
}

void Parser::stmt(){
    Tok p = lex_.peek();
    if (p.type==Token::INT) {
        declaration();
    } else if (p.type==Token::IDENT) {
        assignment();
    } else if (p.type==Token::END) {
        return;
    } else {
        errMsg("Expected declaration or assignment at start of statement");
    }
}

void Parser::declaration(){
    // <decl> -> int <var>{, <var>} [= <const>]  (allow single initializer on last var to match slides)
    expect(Token::INT, "Expected 'int'");
    Tok id = expect(Token::IDENT, "Expected identifier in declaration");
    if (!sym_.declare(id.lexeme)) errMsg("Redeclaration of variable '" + id.lexeme + "'");
    while (accept(Token::COMMA)){
        Tok id2 = expect(Token::IDENT, "Expected identifier after ','");
        if (!sym_.declare(id2.lexeme)) errMsg("Redeclaration of variable '" + id2.lexeme + "'");
    }
    if (accept(Token::ASSIGN)){
        expect(Token::NUMBER, "Expected constant number after '=' in declaration");
    }
}

void Parser::assignment(){
    Tok id = expect(Token::IDENT, "Expected identifier at assignment");
    if (!sym_.isDeclared(id.lexeme)) {
        errMsg("Use of undeclared identifier '" + id.lexeme + "'");
    }
    expect(Token::ASSIGN, "Expected '=' in assignment");
    expr();
}

void Parser::expr(){
    term();
    while (lex_.peek().type==Token::PLUS || lex_.peek().type==Token::MINUS){
        lex_.next();
        term();
    }
}

void Parser::term(){
    factor();
    while (lex_.peek().type==Token::TIMES || lex_.peek().type==Token::DIV){
        lex_.next();
        factor();
    }
}

void Parser::factor(){
    if (accept(Token::IDENT)){
        return;
    } else if (accept(Token::NUMBER)){
        return;
    } else if (accept(Token::LPAREN)){
        expr();
        expect(Token::RPAREN, "Expected ')'");
        return;
    } else {
        errMsg("Expected factor");
    }
}

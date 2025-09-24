#include "Lex.h"
#include <iostream>

void Lexer::skipSpaces(){
    while (true) {
        if (c_ == '\n') { g_line++; }
        if (std::isspace(c_)) { c_ = in_.get(); continue; }
        if (c_=='/' && in_.peek()=='/') { // // comment to end of line
            while (c_!='\n' && c_!=EOF) c_ = in_.get();
            continue;
        }
        break;
    }
}

Tok Lexer::identOrKeyword(){
    std::string s;
    if (std::isalpha(c_) || c_=='_') {
        s.push_back((char)c_);
        c_ = in_.get();
        while (std::isalnum(c_) || c_=='_') {
            s.push_back((char)c_);
            c_ = in_.get();
        }
    }
    if (s=="int") return {Token::INT, s};
    return {Token::IDENT, s};
}

Tok Lexer::number(){
    std::string s;
    while (std::isdigit(c_)) {
        s.push_back((char)c_);
        c_ = in_.get();
    }
    return {Token::NUMBER, s};
}

Tok Lexer::next(){
    if (hasCache_) { hasCache_ = false; return cached_; }
    skipSpaces();
    if (!in_.good()) return {Token::END, ""};
    if (c_==EOF) return {Token::END, ""};

    if (std::isalpha(c_) || c_=='_') return identOrKeyword();
    if (std::isdigit(c_))         return number();

    Tok t{Token::UNKNOWN, std::string(1,(char)c_)};
    switch(c_) {
        case '=': t.type=Token::ASSIGN; break;
        case '+': t.type=Token::PLUS;   break;
        case '-': t.type=Token::MINUS;  break;
        case '*': t.type=Token::TIMES;  break;
        case '/': t.type=Token::DIV;    break;
        case '(': t.type=Token::LPAREN; break;
        case ')': t.type=Token::RPAREN; break;
        case ',': t.type=Token::COMMA;  break;
        case ';': t.type=Token::SEMI;   break;
        default:  t.type=Token::UNKNOWN;break;
    }
    c_ = in_.get();
    return t;
}

Tok Lexer::peek(){
    if (!hasCache_) { cached_ = next(); hasCache_=true; }
    return cached_;
}

const char* tokenName(Token t){
    switch(t){
        case Token::INT: return "INT";
        case Token::IDENT: return "IDENT";
        case Token::NUMBER: return "NUMBER";
        case Token::ASSIGN: return "ASSIGN";
        case Token::PLUS: return "PLUS";
        case Token::MINUS: return "MINUS";
        case Token::TIMES: return "TIMES";
        case Token::DIV: return "DIV";
        case Token::LPAREN: return "LPAREN";
        case Token::RPAREN: return "RPAREN";
        case Token::COMMA: return "COMMA";
        case Token::SEMI: return "SEMI";
        case Token::END: return "END";
        case Token::UNKNOWN: return "UNKNOWN";
    }
    return "?";
}

void printToken(const Tok& t){
    std::cout << tokenName(t.type);
    if (!t.lexeme.empty()) std::cout << "(" << t.lexeme << ")";
}

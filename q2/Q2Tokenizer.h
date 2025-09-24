#pragma once
#include <string>

enum class Q2Tok { A, B, C, ENDFILE, UNKNOWN };

struct Q2Token { Q2Tok type; char ch; int pos; };

class Q2Lexer {
public:
    explicit Q2Lexer(const std::string& s): s_(s), i_(0) {}
    Q2Token next();
    Q2Token peek();
    bool eof() const { return i_ >= (int)s_.size(); }
private:
    std::string s_;
    int i_;
    bool hasCache_ = false;
    Q2Token cached_{Q2Tok::UNKNOWN, 0, 0};
};

const char* q2tokName(Q2Tok t);

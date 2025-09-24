#include "Q2Tokenizer.h"

Q2Token Q2Lexer::next(){
    if (hasCache_) { hasCache_ = false; return cached_; }
    if (i_ >= (int)s_.size()) return {Q2Tok::ENDFILE, 0, i_};
    char c = s_[i_++];
    switch (c){
        case 'a': return {Q2Tok::A, c, i_-1};
        case 'b': return {Q2Tok::B, c, i_-1};
        case 'c': return {Q2Tok::C, c, i_-1};
        default:  return {Q2Tok::UNKNOWN, c, i_-1};
    }
}

Q2Token Q2Lexer::peek(){
    if (!hasCache_) { cached_ = next(); hasCache_ = true; }
    return cached_;
}

const char* q2tokName(Q2Tok t){
    switch(t){
        case Q2Tok::A: return "A";
        case Q2Tok::B: return "B";
        case Q2Tok::C: return "C";
        case Q2Tok::ENDFILE: return "ENDFILE";
        case Q2Tok::UNKNOWN: return "UNKNOWN";
    }
    return "?";
}

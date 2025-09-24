#pragma once
#include <string>
#include <iostream>

extern int g_line;
extern std::string g_filename;

[[noreturn]] inline void errMsg(const std::string& msg) {
    std::cerr << g_filename << ":" << g_line << ": error: " << msg << std::endl;
    std::exit(1);
}

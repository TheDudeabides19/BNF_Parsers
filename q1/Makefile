CXX ?= g++
CXXFLAGS ?= -std=c++17 -O2 -Wall
SRC = Globals.cpp SymbolTable.cpp Lex.cpp Bnf.cpp main.cpp

all: q1
q1: $(SRC)
	$(CXX) $(CXXFLAGS) -o q1 $(SRC)

clean:
	rm -f q1

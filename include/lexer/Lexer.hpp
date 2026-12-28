
#ifndef TENSORFORGE_LEXER_HPP
#define TENSORFORGE_LEXER_HPP

#include "lexer/Token.hpp"
#include <string>
#include <vector>

using namespace std;

namespace tensorforge {

class Lexer {
private:
    string source;
    vector<Token> tokens;

    size_t position;
    size_t line;
    size_t column;

    char currentChar() const;
    char peek() const;
    void advance();
    void skipWhitespace();
    void tokenizeIdentifier();
    void tokenizeNumber();

public:
    explicit Lexer(const string& source);

    vector<Token> tokenize();
};

}

#endif

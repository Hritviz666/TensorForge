
#ifndef TENSORFORGE_TOKEN_HPP
#define TENSORFORGE_TOKEN_HPP

#include <cstddef>
#include <string>
#include <utility>

using namespace std;

namespace tensorforge {

enum class TokenType {
    Identifier,
    Number,

    Tensor,

    Plus,
    Minus,
    Star,
    Slash,

    Equal,

    LeftParen,
    RightParen,
    Comma,
    Semicolon,

    EndOfFile,
    Invalid
};


struct Token {
    TokenType type;
    string lexeme;
    size_t line;
    size_t column;

    Token(TokenType type, string lexeme, size_t line, size_t column);
};


} 

#endif 

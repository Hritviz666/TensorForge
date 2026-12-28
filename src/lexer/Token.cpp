
#include "lexer/Token.hpp"

namespace tensorforge {

Token::Token(
    TokenType type,
    string lexeme,
    size_t line,
    size_t column
)
    : type(type),
      lexeme(move(lexeme)),
      line(line),
      column(column) {}

}

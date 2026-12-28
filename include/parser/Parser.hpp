
#ifndef TENSORFORGE_PARSER_HPP
#define TENSORFORGE_PARSER_HPP

#include "ast/AST.hpp"
#include "lexer/Token.hpp"
#include <string>
#include <vector>
#include <memory>

using namespace std;

namespace tensorforge {

class Parser {
private:
    vector<Token> tokens;
    size_t current;

    const Token& peek() const;
    const Token& previous() const;

    bool isAtEnd() const;
    bool check(TokenType type) const;
    bool match(TokenType type);

    const Token& consume(TokenType type, const string& message);

    unique_ptr<Stmt> parseStatement();
    unique_ptr<Expr> parseExpression();
    unique_ptr<Expr> parseTerm();
    unique_ptr<Expr> parsePrimary();

public:
    explicit Parser(vector<Token> tokens);

    unique_ptr<Program> parse();
};

}

#endif

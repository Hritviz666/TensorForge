
#include "parser/Parser.hpp"
#include <stdexcept>
#include <utility>

using namespace std;

namespace tensorforge {

Parser::Parser(vector<Token> tokens)
    : tokens(move(tokens)), current(0) {}

const Token& Parser::peek() const {
    return tokens[current];
}

const Token& Parser::previous() const {
    return tokens[current - 1];
}

bool Parser::isAtEnd() const {
    return peek().type == TokenType::EndOfFile;
}

bool Parser::check(TokenType type) const {
    if (isAtEnd()) {
        return type == TokenType::EndOfFile;
    }

    return peek().type == type;
}

bool Parser::match(TokenType type) {
    if (!check(type)) {
        return false;
    }

    if (!isAtEnd()) {
        current++;
    }

    return true;
}

const Token& Parser::consume(TokenType type, const string& message) {
    if (check(type)) {
        const Token& token = peek();

        if (!isAtEnd()) {
            current++;
        }

        return token;
    }

    throw runtime_error(
        message + " at line " +
        to_string(peek().line) +
        ", column " +
        to_string(peek().column)
    );
}

unique_ptr<Stmt> Parser::parseStatement() {
    const Token& name = consume(
        TokenType::Identifier,
        "Expected variable name"
    );

    consume(
        TokenType::Equal,
        "Expected '=' after variable name"
    );

    unique_ptr<Expr> value = parseExpression();

    consume(
        TokenType::Semicolon,
        "Expected ';' after expression"
    );

    return make_unique<AssignmentStmt>(
        name.lexeme,
        move(value)
    );
}

unique_ptr<Expr> Parser::parseExpression() {
    unique_ptr<Expr> expr = parseTerm();

    while (match(TokenType::Plus) || match(TokenType::Minus)) {
        TokenType op = previous().type;
        unique_ptr<Expr> right = parseTerm();

        expr = make_unique<BinaryExpr>(
            move(expr),
            op,
            move(right)
        );
    }

    return expr;
}

unique_ptr<Expr> Parser::parseTerm() {
    unique_ptr<Expr> expr = parsePrimary();

    while (match(TokenType::Star) || match(TokenType::Slash)) {
        TokenType op = previous().type;
        unique_ptr<Expr> right = parsePrimary();

        expr = make_unique<BinaryExpr>(
            move(expr),
            op,
            move(right)
        );
    }

    return expr;
}

unique_ptr<Expr> Parser::parsePrimary() {
    if (match(TokenType::Number)) {
        return make_unique<NumberExpr>(
            previous().lexeme
        );
    }

    if (match(TokenType::Identifier)) {
        return make_unique<VariableExpr>(
            previous().lexeme
        );
    }

    if (match(TokenType::Tensor)) {
        consume(
            TokenType::LeftParen,
            "Expected '(' after tensor"
        );

        vector<unique_ptr<Expr>> arguments;

        arguments.push_back(parseExpression());

        while (match(TokenType::Comma)) {
            arguments.push_back(parseExpression());
        }

        consume(
            TokenType::RightParen,
            "Expected ')' after tensor arguments"
        );

        return make_unique<TensorCallExpr>(
            move(arguments)
        );
    }

    if (match(TokenType::LeftParen)) {
        unique_ptr<Expr> expr = parseExpression();

        consume(
            TokenType::RightParen,
            "Expected ')' after expression"
        );

        return expr;
    }

    throw runtime_error(
        "Unexpected token '" +
        peek().lexeme +
        "' at line " +
        to_string(peek().line) +
        ", column " +
        to_string(peek().column)
    );
}

unique_ptr<Program> Parser::parse() {
    auto program = make_unique<Program>();

    while (!isAtEnd()) {
        program->statements.push_back(
            parseStatement()
        );
    }

    return program;
}

}

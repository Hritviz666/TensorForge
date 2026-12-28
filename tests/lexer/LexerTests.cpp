
#include "lexer/Lexer.hpp"
#include <gtest/gtest.h>

using namespace std;
using namespace tensorforge;

TEST(LexerTests, IdentifiesIdentifiers) {
    Lexer lexer("A B tensorData");
    vector<Token> tokens = lexer.tokenize();

    ASSERT_EQ(tokens.size(), 4);
    EXPECT_EQ(tokens[0].type, TokenType::Identifier);
    EXPECT_EQ(tokens[0].lexeme, "A");
    EXPECT_EQ(tokens[1].lexeme, "B");
    EXPECT_EQ(tokens[2].lexeme, "tensorData");
}

TEST(LexerTests, IdentifiesTensorKeyword) {
    Lexer lexer("tensor");
    vector<Token> tokens = lexer.tokenize();

    EXPECT_EQ(tokens[0].type, TokenType::Tensor);
}

TEST(LexerTests, IdentifiesIntegerNumbers) {
    Lexer lexer("10 256 1024");
    vector<Token> tokens = lexer.tokenize();

    ASSERT_EQ(tokens.size(), 4);
    EXPECT_EQ(tokens[0].type, TokenType::Number);
    EXPECT_EQ(tokens[0].lexeme, "10");
    EXPECT_EQ(tokens[1].lexeme, "256");
    EXPECT_EQ(tokens[2].lexeme, "1024");
}

TEST(LexerTests, IdentifiesFloatingPointNumbers) {
    Lexer lexer("2.5 0.75 .5 1e3 2.5e-2");
    vector<Token> tokens = lexer.tokenize();

    ASSERT_EQ(tokens.size(), 6);

    EXPECT_EQ(tokens[0].lexeme, "2.5");
    EXPECT_EQ(tokens[1].lexeme, "0.75");
    EXPECT_EQ(tokens[2].lexeme, ".5");
    EXPECT_EQ(tokens[3].lexeme, "1e3");
    EXPECT_EQ(tokens[4].lexeme, "2.5e-2");

    for (size_t i = 0; i < 5; i++) {
        EXPECT_EQ(tokens[i].type, TokenType::Number);
    }
}

TEST(LexerTests, IdentifiesArithmeticOperators) {
    Lexer lexer("+ - * /");
    vector<Token> tokens = lexer.tokenize();

    ASSERT_EQ(tokens.size(), 5);

    EXPECT_EQ(tokens[0].type, TokenType::Plus);
    EXPECT_EQ(tokens[1].type, TokenType::Minus);
    EXPECT_EQ(tokens[2].type, TokenType::Star);
    EXPECT_EQ(tokens[3].type, TokenType::Slash);
}

TEST(LexerTests, IdentifiesAssignmentAndDelimiters) {
    Lexer lexer("= ( ) , ;");
    vector<Token> tokens = lexer.tokenize();

    ASSERT_EQ(tokens.size(), 6);

    EXPECT_EQ(tokens[0].type, TokenType::Equal);
    EXPECT_EQ(tokens[1].type, TokenType::LeftParen);
    EXPECT_EQ(tokens[2].type, TokenType::RightParen);
    EXPECT_EQ(tokens[3].type, TokenType::Comma);
    EXPECT_EQ(tokens[4].type, TokenType::Semicolon);
}

TEST(LexerTests, IdentifiesInvalidCharacters) {
    Lexer lexer("@");
    vector<Token> tokens = lexer.tokenize();

    ASSERT_EQ(tokens.size(), 2);
    EXPECT_EQ(tokens[0].type, TokenType::Invalid);
    EXPECT_EQ(tokens[0].lexeme, "@");
}

TEST(LexerTests, AddsEndOfFileToken) {
    Lexer lexer("A = 10;");
    vector<Token> tokens = lexer.tokenize();

    EXPECT_EQ(tokens.back().type, TokenType::EndOfFile);
}

TEST(LexerTests, TracksLineAndColumn) {
    Lexer lexer("A = 2;\nB = 3;");
    vector<Token> tokens = lexer.tokenize();

    EXPECT_EQ(tokens[0].line, 1);
    EXPECT_EQ(tokens[0].column, 1);

    EXPECT_EQ(tokens[4].lexeme, "B");
    EXPECT_EQ(tokens[4].line, 2);
    EXPECT_EQ(tokens[4].column, 1);
}

TEST(LexerTests, HandlesWhitespace) {
    Lexer lexer("  A   +   B  ");
    vector<Token> tokens = lexer.tokenize();

    ASSERT_EQ(tokens.size(), 4);

    EXPECT_EQ(tokens[0].lexeme, "A");
    EXPECT_EQ(tokens[1].type, TokenType::Plus);
    EXPECT_EQ(tokens[2].lexeme, "B");
}


#include "lexer/Lexer.hpp"
#include "parser/Parser.hpp"
#include <gtest/gtest.h>
#include <stdexcept>

using namespace std;
using namespace tensorforge;

unique_ptr<Program> parseSource(const string& source) {
    Lexer lexer(source);
    vector<Token> tokens = lexer.tokenize();

    Parser parser(move(tokens));
    return parser.parse();
}

TEST(ParserTests, ParsesSimpleAssignment) {
    auto program = parseSource("A = 10;");

    ASSERT_EQ(program->statements.size(), 1);

    auto* assignment = dynamic_cast<AssignmentStmt*>(
        program->statements[0].get()
    );

    ASSERT_NE(assignment, nullptr);
    EXPECT_EQ(assignment->name, "A");

    EXPECT_NE(
        dynamic_cast<NumberExpr*>(assignment->value.get()),
        nullptr
    );
}

TEST(ParserTests, ParsesVariableAssignment) {
    auto program = parseSource("B = A;");

    auto* assignment = dynamic_cast<AssignmentStmt*>(
        program->statements[0].get()
    );

    ASSERT_NE(assignment, nullptr);

    auto* variable = dynamic_cast<VariableExpr*>(
        assignment->value.get()
    );

    ASSERT_NE(variable, nullptr);
    EXPECT_EQ(variable->name, "A");
}

TEST(ParserTests, ParsesAddition) {
    auto program = parseSource("C = A + B;");

    auto* assignment = dynamic_cast<AssignmentStmt*>(
        program->statements[0].get()
    );

    ASSERT_NE(assignment, nullptr);

    auto* binary = dynamic_cast<BinaryExpr*>(
        assignment->value.get()
    );

    ASSERT_NE(binary, nullptr);
    EXPECT_EQ(binary->op, TokenType::Plus);
}

TEST(ParserTests, ParsesOperatorPrecedence) {
    auto program = parseSource("D = A + B * 2;");

    auto* assignment = dynamic_cast<AssignmentStmt*>(
        program->statements[0].get()
    );

    ASSERT_NE(assignment, nullptr);

    auto* root = dynamic_cast<BinaryExpr*>(
        assignment->value.get()
    );

    ASSERT_NE(root, nullptr);
    EXPECT_EQ(root->op, TokenType::Plus);

    auto* right = dynamic_cast<BinaryExpr*>(
        root->right.get()
    );

    ASSERT_NE(right, nullptr);
    EXPECT_EQ(right->op, TokenType::Star);
}

TEST(ParserTests, ParsesParenthesizedExpression) {
    auto program = parseSource("E = (A + B) * C;");

    auto* assignment = dynamic_cast<AssignmentStmt*>(
        program->statements[0].get()
    );

    ASSERT_NE(assignment, nullptr);

    auto* root = dynamic_cast<BinaryExpr*>(
        assignment->value.get()
    );

    ASSERT_NE(root, nullptr);
    EXPECT_EQ(root->op, TokenType::Star);

    auto* left = dynamic_cast<BinaryExpr*>(
        root->left.get()
    );

    ASSERT_NE(left, nullptr);
    EXPECT_EQ(left->op, TokenType::Plus);
}

TEST(ParserTests, ParsesTensorDeclaration) {
    auto program = parseSource("A = tensor(1024);");

    auto* assignment = dynamic_cast<AssignmentStmt*>(
        program->statements[0].get()
    );

    ASSERT_NE(assignment, nullptr);

    auto* tensor = dynamic_cast<TensorCallExpr*>(
        assignment->value.get()
    );

    ASSERT_NE(tensor, nullptr);
    ASSERT_EQ(tensor->arguments.size(), 1);

    auto* size = dynamic_cast<NumberExpr*>(
        tensor->arguments[0].get()
    );

    ASSERT_NE(size, nullptr);
    EXPECT_EQ(size->value, "1024");
}

TEST(ParserTests, ParsesMultipleStatements) {
    auto program = parseSource(
        "A = tensor(1024);"
        "B = tensor(1024);"
        "C = A + B;"
    );

    EXPECT_EQ(program->statements.size(), 3);
}

TEST(ParserTests, ParsesComplexExpression) {
    auto program = parseSource(
        "D = A + B * 2.0 - C / 3.0;"
    );

    ASSERT_EQ(program->statements.size(), 1);

    auto* assignment = dynamic_cast<AssignmentStmt*>(
        program->statements[0].get()
    );

    ASSERT_NE(assignment, nullptr);
    EXPECT_EQ(assignment->name, "D");
    EXPECT_NE(
        dynamic_cast<BinaryExpr*>(assignment->value.get()),
        nullptr
    );
}

TEST(ParserTests, RejectsMissingSemicolon) {
    EXPECT_THROW(
        parseSource("A = 10"),
        runtime_error
    );
}

TEST(ParserTests, RejectsMissingAssignmentOperator) {
    EXPECT_THROW(
        parseSource("A 10;"),
        runtime_error
    );
}

TEST(ParserTests, RejectsUnclosedParenthesis) {
    EXPECT_THROW(
        parseSource("A = (B + C;"),
        runtime_error
    );
}

TEST(ParserTests, RejectsInvalidExpression) {
    EXPECT_THROW(
        parseSource("A = ;"),
        runtime_error
    );
}

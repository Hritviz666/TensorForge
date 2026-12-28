
#include "lexer/Lexer.hpp"
#include "parser/Parser.hpp"
#include "semantic/Semantic.hpp"
#include <gtest/gtest.h>
#include <stdexcept>

using namespace std;
using namespace tensorforge;

unique_ptr<Program> parseProgram(const string& source) {
    Lexer lexer(source);
    Parser parser(lexer.tokenize());
    return parser.parse();
}

void analyzeSource(const string& source) {
    auto program = parseProgram(source);
    SemanticAnalyzer analyzer;
    analyzer.analyze(*program);
}

TEST(SemanticTests, AcceptsScalarAssignment) {
    EXPECT_NO_THROW(analyzeSource("A = 10;"));
}

TEST(SemanticTests, AcceptsTensorDeclaration) {
    EXPECT_NO_THROW(analyzeSource("A = tensor(1024);"));
}

TEST(SemanticTests, AcceptsMultipleTensorDeclarations) {
    EXPECT_NO_THROW(
        analyzeSource(
            "A = tensor(1024);"
            "B = tensor(1024);"
        )
    );
}

TEST(SemanticTests, AcceptsTensorArithmetic) {
    EXPECT_NO_THROW(
        analyzeSource(
            "A = tensor(1024);"
            "B = tensor(1024);"
            "C = A + B;"
        )
    );
}

TEST(SemanticTests, AcceptsTensorScalarArithmetic) {
    EXPECT_NO_THROW(
        analyzeSource(
            "A = tensor(1024);"
            "B = A * 2.0;"
        )
    );
}

TEST(SemanticTests, RejectsUndefinedVariable) {
    EXPECT_THROW(
        analyzeSource("A = B + 10;"),
        runtime_error
    );
}

TEST(SemanticTests, RejectsTensorShapeMismatch) {
    EXPECT_THROW(
        analyzeSource(
            "A = tensor(1024);"
            "B = tensor(512);"
            "C = A + B;"
        ),
        runtime_error
    );
}

TEST(SemanticTests, AcceptsMatchingTensorShapes) {
    EXPECT_NO_THROW(
        analyzeSource(
            "A = tensor(512);"
            "B = tensor(512);"
            "C = A * B;"
        )
    );
}

TEST(SemanticTests, RejectsZeroTensorDimension) {
    EXPECT_THROW(
        analyzeSource("A = tensor(0);"),
        runtime_error
    );
}

TEST(SemanticTests, RejectsMultipleTensorArguments) {
    EXPECT_THROW(
        analyzeSource("A = tensor(10, 20);"),
        runtime_error
    );
}

TEST(SemanticTests, RejectsNonLiteralTensorDimension) {
    EXPECT_THROW(
        analyzeSource(
            "N = 1024;"
            "A = tensor(N);"
        ),
        runtime_error
    );
}

TEST(SemanticTests, SupportsReassignment) {
    EXPECT_NO_THROW(
        analyzeSource(
            "A = 10;"
            "A = 20;"
        )
    );
}

TEST(SemanticTests, RejectsUndefinedVariableInExpression) {
    EXPECT_THROW(
        analyzeSource(
            "A = tensor(1024);"
            "B = A + C;"
        ),
        runtime_error
    );
}


#include "lexer/Lexer.hpp"
#include "parser/Parser.hpp"
#include "ir/IR.hpp"
#include <gtest/gtest.h>

using namespace std;
using namespace tensorforge;

IRProgram generateIR(const string& source) {
    Lexer lexer(source);
    Parser parser(lexer.tokenize());

    auto ast = parser.parse();

    IRGenerator generator;

    return generator.generate(*ast);
}

TEST(IRTests, GeneratesConstantInstruction) {
    IRProgram ir = generateIR("A = 10;");

    const auto& instructions = ir.getInstructions();

    ASSERT_EQ(instructions.size(), 2);

    EXPECT_EQ(instructions[0].opcode, IROpcode::LoadConstant);
    EXPECT_EQ(instructions[0].operand1.value, "10");
    EXPECT_EQ(instructions[1].opcode, IROpcode::StoreVariable);
    EXPECT_EQ(instructions[1].result, "A");
}

TEST(IRTests, GeneratesVariableInstruction) {
    IRProgram ir = generateIR(
        "A = 10;"
        "B = A;"
    );

    const auto& instructions = ir.getInstructions();

    ASSERT_EQ(instructions.size(), 4);

    EXPECT_EQ(instructions[2].opcode, IROpcode::LoadVariable);
    EXPECT_EQ(instructions[2].operand1.value, "A");
}

TEST(IRTests, GeneratesTensorInstruction) {
    IRProgram ir = generateIR("A = tensor(1024);");

    const auto& instructions = ir.getInstructions();

    ASSERT_EQ(instructions.size(), 3);

    EXPECT_EQ(instructions[0].opcode, IROpcode::LoadConstant);
    EXPECT_EQ(instructions[1].opcode, IROpcode::CreateTensor);
    EXPECT_EQ(instructions[2].opcode, IROpcode::StoreVariable);
}

TEST(IRTests, GeneratesAdditionInstruction) {
    IRProgram ir = generateIR("C = A + B;");

    const auto& instructions = ir.getInstructions();

    ASSERT_EQ(instructions.size(), 4);

    EXPECT_EQ(instructions[2].opcode, IROpcode::Add);
    EXPECT_EQ(instructions[3].opcode, IROpcode::StoreVariable);
}

TEST(IRTests, GeneratesSubtractionInstruction) {
    IRProgram ir = generateIR("C = A - B;");

    const auto& instructions = ir.getInstructions();

    ASSERT_EQ(instructions.size(), 4);
    EXPECT_EQ(instructions[2].opcode, IROpcode::Subtract);
}

TEST(IRTests, GeneratesMultiplicationInstruction) {
    IRProgram ir = generateIR("C = A * B;");

    const auto& instructions = ir.getInstructions();

    ASSERT_EQ(instructions.size(), 4);
    EXPECT_EQ(instructions[2].opcode, IROpcode::Multiply);
}

TEST(IRTests, GeneratesDivisionInstruction) {
    IRProgram ir = generateIR("C = A / B;");

    const auto& instructions = ir.getInstructions();

    ASSERT_EQ(instructions.size(), 4);
    EXPECT_EQ(instructions[2].opcode, IROpcode::Divide);
}

TEST(IRTests, GeneratesComplexExpression) {
    IRProgram ir = generateIR("D = A + B * 2.0;");

    const auto& instructions = ir.getInstructions();

    ASSERT_EQ(instructions.size(), 6);

    EXPECT_EQ(instructions[0].opcode, IROpcode::LoadVariable);
    EXPECT_EQ(instructions[1].opcode, IROpcode::LoadVariable);
    EXPECT_EQ(instructions[2].opcode, IROpcode::LoadConstant);
    EXPECT_EQ(instructions[3].opcode, IROpcode::Multiply);
    EXPECT_EQ(instructions[4].opcode, IROpcode::Add);
    EXPECT_EQ(instructions[5].opcode, IROpcode::StoreVariable);
}

TEST(IRTests, ResetsTemporaryCounterBetweenGenerations) {
    Lexer lexer("A = 10;");
    Parser parser(lexer.tokenize());

    auto ast = parser.parse();

    IRGenerator generator;

    IRProgram first = generator.generate(*ast);
    IRProgram second = generator.generate(*ast);

    ASSERT_FALSE(first.getInstructions().empty());
    ASSERT_FALSE(second.getInstructions().empty());

    EXPECT_EQ(
        first.getInstructions()[0].result,
        second.getInstructions()[0].result
    );
}

TEST(IRTests, ClearsPreviousInstructions) {
    Lexer lexer("A = 10;");
    Parser parser(lexer.tokenize());

    auto ast = parser.parse();

    IRGenerator generator;

    IRProgram first = generator.generate(*ast);
    IRProgram second = generator.generate(*ast);

    EXPECT_EQ(
        first.getInstructions().size(),
        second.getInstructions().size()
    );
}

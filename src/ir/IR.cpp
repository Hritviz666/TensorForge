
#include "ir/IR.hpp"
#include <iostream>
#include <stdexcept>
#include <utility>

using namespace std;

namespace tensorforge {

IROperand::IROperand(string value, bool isConstant)
    : value(move(value)), isConstant(isConstant) {}

IRInstruction::IRInstruction(
    IROpcode opcode,
    string result,
    IROperand operand1,
    IROperand operand2
)
    : opcode(opcode),
      result(move(result)),
      operand1(move(operand1)),
      operand2(move(operand2)) {}

void IRProgram::addInstruction(const IRInstruction& instruction) {
    instructions.push_back(instruction);
}

const vector<IRInstruction>& IRProgram::getInstructions() const {
    return instructions;
}

void IRProgram::clear() {
    instructions.clear();
}

void IRProgram::print() const {
    for (const auto& instruction : instructions) {
        switch (instruction.opcode) {
            case IROpcode::LoadConstant:
                cout << instruction.result << " = "
                     << instruction.operand1.value << '\n';
                break;

            case IROpcode::LoadVariable:
                cout << instruction.result << " = "
                     << instruction.operand1.value << '\n';
                break;

            case IROpcode::StoreVariable:
                cout << instruction.result << " = "
                     << instruction.operand1.value << '\n';
                break;

            case IROpcode::CreateTensor:
                cout << instruction.result << " = tensor("
                     << instruction.operand1.value << ")\n";
                break;

            case IROpcode::Add:
                cout << instruction.result << " = "
                     << instruction.operand1.value << " + "
                     << instruction.operand2.value << '\n';
                break;

            case IROpcode::Subtract:
                cout << instruction.result << " = "
                     << instruction.operand1.value << " - "
                     << instruction.operand2.value << '\n';
                break;

            case IROpcode::Multiply:
                cout << instruction.result << " = "
                     << instruction.operand1.value << " * "
                     << instruction.operand2.value << '\n';
                break;

            case IROpcode::Divide:
                cout << instruction.result << " = "
                     << instruction.operand1.value << " / "
                     << instruction.operand2.value << '\n';
                break;
        }
    }
}

IRGenerator::IRGenerator()
    : temporaryCounter(0) {}

string IRGenerator::createTemporary() {
    return "t" + to_string(temporaryCounter++);
}

string IRGenerator::generateNumber(const NumberExpr* expr) {
    if (expr == nullptr) {
        throw runtime_error("Invalid number expression");
    }

    string result = createTemporary();

    program.addInstruction(
        IRInstruction(
            IROpcode::LoadConstant,
            result,
            IROperand(expr->value, true),
            IROperand("", false)
        )
    );

    return result;
}

string IRGenerator::generateVariable(const VariableExpr* expr) {
    if (expr == nullptr) {
        throw runtime_error("Invalid variable expression");
    }

    string result = createTemporary();

    program.addInstruction(
        IRInstruction(
            IROpcode::LoadVariable,
            result,
            IROperand(expr->name, false),
            IROperand("", false)
        )
    );

    return result;
}

string IRGenerator::generateBinary(const BinaryExpr* expr) {
    if (expr == nullptr || !expr->left || !expr->right) {
        throw runtime_error("Invalid binary expression");
    }

    string left = generateExpression(expr->left.get());
    string right = generateExpression(expr->right.get());

    IROpcode opcode;

    switch (expr->op) {
        case TokenType::Plus:
            opcode = IROpcode::Add;
            break;

        case TokenType::Minus:
            opcode = IROpcode::Subtract;
            break;

        case TokenType::Star:
            opcode = IROpcode::Multiply;
            break;

        case TokenType::Slash:
            opcode = IROpcode::Divide;
            break;

        default:
            throw runtime_error("Unsupported binary operator");
    }

    string result = createTemporary();

    program.addInstruction(
        IRInstruction(
            opcode,
            result,
            IROperand(left, false),
            IROperand(right, false)
        )
    );

    return result;
}

string IRGenerator::generateTensorCall(const TensorCallExpr* expr) {
    if (expr == nullptr || expr->arguments.size() != 1) {
        throw runtime_error("Invalid tensor call");
    }

    string dimension = generateExpression(expr->arguments[0].get());
    string result = createTemporary();

    program.addInstruction(
        IRInstruction(
            IROpcode::CreateTensor,
            result,
            IROperand(dimension, false),
            IROperand("", false)
        )
    );

    return result;
}

string IRGenerator::generateExpression(const Expr* expr) {
    if (expr == nullptr) {
        throw runtime_error("Invalid expression");
    }

    if (auto* number = dynamic_cast<const NumberExpr*>(expr)) {
        return generateNumber(number);
    }

    if (auto* variable = dynamic_cast<const VariableExpr*>(expr)) {
        return generateVariable(variable);
    }

    if (auto* binary = dynamic_cast<const BinaryExpr*>(expr)) {
        return generateBinary(binary);
    }

    if (auto* tensor = dynamic_cast<const TensorCallExpr*>(expr)) {
        return generateTensorCall(tensor);
    }

    throw runtime_error("Unknown expression type");
}

void IRGenerator::generateStatement(const Stmt* stmt) {
    auto* assignment = dynamic_cast<const AssignmentStmt*>(stmt);

    if (assignment == nullptr) {
        throw runtime_error("Unsupported statement type");
    }

    string value = generateExpression(assignment->value.get());

    program.addInstruction(
        IRInstruction(
            IROpcode::StoreVariable,
            assignment->name,
            IROperand(value, false),
            IROperand("", false)
        )
    );
}

IRProgram IRGenerator::generate(const Program& ast) {
    program.clear();
    temporaryCounter = 0;

    for (const auto& statement : ast.statements) {
        generateStatement(statement.get());
    }

    return program;
}

}

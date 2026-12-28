
#ifndef TENSORFORGE_IR_HPP
#define TENSORFORGE_IR_HPP

#include "lexer/Token.hpp"
#include "semantic/Semantic.hpp"
#include <string>
#include <vector>
#include <unordered_map>

using namespace std;

namespace tensorforge {

enum class IROpcode {
    LoadConstant,
    LoadVariable,
    StoreVariable,
    CreateTensor,
    Add,
    Subtract,
    Multiply,
    Divide
};

struct IROperand {
    string value;
    bool isConstant;

    IROperand(string value, bool isConstant);
};

struct IRInstruction {
    IROpcode opcode;
    string result;
    IROperand operand1;
    IROperand operand2;

    IRInstruction(
        IROpcode opcode,
        string result,
        IROperand operand1,
        IROperand operand2
    );
};

class IRProgram {
private:
    vector<IRInstruction> instructions;

public:
    void addInstruction(const IRInstruction& instruction);

    const vector<IRInstruction>& getInstructions() const;

    void clear();

    void print() const;
};

class IRGenerator {
private:
    IRProgram program;
    size_t temporaryCounter;

    string createTemporary();

    string generateExpression(const Expr* expr);

    string generateNumber(const NumberExpr* expr);
    string generateVariable(const VariableExpr* expr);
    string generateBinary(const BinaryExpr* expr);
    string generateTensorCall(const TensorCallExpr* expr);

    void generateStatement(const Stmt* stmt);

public:
    IRGenerator();

    IRProgram generate(const Program& ast);
};

}

#endif

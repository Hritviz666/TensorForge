
#include "semantic/Semantic.hpp"
#include <stdexcept>
#include <utility>

using namespace std;

namespace tensorforge {

TypeInfo::TypeInfo()
    : isTensor(false) {}

TypeInfo::TypeInfo(vector<size_t> shape)
    : isTensor(true), shape(move(shape)) {}

bool TypeInfo::operator==(const TypeInfo& other) const {
    return isTensor == other.isTensor && shape == other.shape;
}

bool TypeInfo::operator!=(const TypeInfo& other) const {
    return !(*this == other);
}

SemanticAnalyzer::SemanticAnalyzer() = default;

TypeInfo SemanticAnalyzer::analyzeNumber(const NumberExpr* expr) {
    if (expr == nullptr) {
        throw runtime_error("Invalid number expression");
    }

    return TypeInfo();
}

TypeInfo SemanticAnalyzer::analyzeVariable(const VariableExpr* expr) {
    if (expr == nullptr) {
        throw runtime_error("Invalid variable expression");
    }

    auto it = symbolTable.find(expr->name);

    if (it == symbolTable.end()) {
        throw runtime_error(
            "Undefined variable: " + expr->name
        );
    }

    return it->second.type;
}

TypeInfo SemanticAnalyzer::analyzeBinary(const BinaryExpr* expr) {
    if (expr == nullptr || !expr->left || !expr->right) {
        throw runtime_error("Invalid binary expression");
    }

    TypeInfo leftType = analyzeExpression(expr->left.get());
    TypeInfo rightType = analyzeExpression(expr->right.get());

    if (leftType.isTensor && rightType.isTensor) {
        if (leftType.shape != rightType.shape) {
            throw runtime_error(
                "Tensor shape mismatch in binary expression"
            );
        }

        return leftType;
    }

    if (leftType.isTensor) {
        return leftType;
    }

    if (rightType.isTensor) {
        return rightType;
    }

    return TypeInfo();
}

TypeInfo SemanticAnalyzer::analyzeTensorCall(const TensorCallExpr* expr) {
    if (expr == nullptr) {
        throw runtime_error("Invalid tensor expression");
    }

    if (expr->arguments.size() != 1) {
        throw runtime_error(
            "tensor() expects exactly one dimension argument"
        );
    }

    const auto* dimension = dynamic_cast<const NumberExpr*>(
        expr->arguments[0].get()
    );

    if (dimension == nullptr) {
        throw runtime_error(
            "Tensor dimension must be a positive integer literal"
        );
    }

    size_t size = 0;

    try {
        size_t processed = 0;

        size = stoull(dimension->value, &processed);

        if (processed != dimension->value.size() ||
            size == 0 ||
            size > static_cast<size_t>(-1)) {
            throw runtime_error(
                "Invalid tensor dimension: " + dimension->value
            );
        }
    } catch (const invalid_argument&) {
        throw runtime_error(
            "Invalid tensor dimension: " + dimension->value
        );
    } catch (const out_of_range&) {
        throw runtime_error(
            "Tensor dimension out of range: " + dimension->value
        );
    }

    return TypeInfo({size});
}

TypeInfo SemanticAnalyzer::analyzeExpression(const Expr* expr) {
    if (expr == nullptr) {
        throw runtime_error("Invalid expression");
    }

    if (auto* number = dynamic_cast<const NumberExpr*>(expr)) {
        return analyzeNumber(number);
    }

    if (auto* variable = dynamic_cast<const VariableExpr*>(expr)) {
        return analyzeVariable(variable);
    }

    if (auto* binary = dynamic_cast<const BinaryExpr*>(expr)) {
        return analyzeBinary(binary);
    }

    if (auto* tensor = dynamic_cast<const TensorCallExpr*>(expr)) {
        return analyzeTensorCall(tensor);
    }

    throw runtime_error("Unknown expression type");
}

void SemanticAnalyzer::analyzeStatement(const Stmt* stmt) {
    if (stmt == nullptr) {
        throw runtime_error("Invalid statement");
    }

    auto* assignment = dynamic_cast<const AssignmentStmt*>(stmt);

    if (assignment == nullptr) {
        throw runtime_error("Unknown statement type");
    }

    if (assignment->name.empty()) {
        throw runtime_error("Invalid assignment target");
    }

    TypeInfo type = analyzeExpression(assignment->value.get());

    symbolTable[assignment->name] = {
        assignment->name,
        move(type)
    };
}

void SemanticAnalyzer::analyze(const Program& program) {
    clear();

    for (const auto& statement : program.statements) {
        analyzeStatement(statement.get());
    }
}

const unordered_map<string, SymbolInfo>&
SemanticAnalyzer::getSymbolTable() const {
    return symbolTable;
}

void SemanticAnalyzer::clear() {
    symbolTable.clear();
}

}

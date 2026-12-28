
#ifndef TENSORFORGE_SEMANTIC_HPP
#define TENSORFORGE_SEMANTIC_HPP

#include "ast/AST.hpp"
#include <string>
#include <vector>
#include <unordered_map>

using namespace std;

namespace tensorforge {

struct TypeInfo {
    bool isTensor;
    vector<size_t> shape;

    TypeInfo();

    explicit TypeInfo(vector<size_t> shape);

    bool operator==(const TypeInfo& other) const;
    bool operator!=(const TypeInfo& other) const;
};

struct SymbolInfo {
    string name;
    TypeInfo type;
};

class SemanticAnalyzer {
private:
    unordered_map<string, SymbolInfo> symbolTable;

    TypeInfo analyzeExpression(const Expr* expr);
    void analyzeStatement(const Stmt* stmt);

    TypeInfo analyzeNumber(const NumberExpr* expr);
    TypeInfo analyzeVariable(const VariableExpr* expr);
    TypeInfo analyzeBinary(const BinaryExpr* expr);
    TypeInfo analyzeTensorCall(const TensorCallExpr* expr);

public:
    SemanticAnalyzer();

    void analyze(const Program& program);

    const unordered_map<string, SymbolInfo>& getSymbolTable() const;

    void clear();
};

}

#endif

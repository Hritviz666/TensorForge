
#ifndef TENSORFORGE_AST_HPP
#define TENSORFORGE_AST_HPP

#include "lexer/Token.hpp"
#include <memory>
#include <string>
#include <vector>

using namespace std;

namespace tensorforge {

class ASTNode {
public:
    virtual ~ASTNode() = default;
};

class Expr : public ASTNode {
public:
    virtual ~Expr() = default;
};

class NumberExpr : public Expr {
public:
    string value;

    explicit NumberExpr(string value)
        : value(move(value)) {}
};

class VariableExpr : public Expr {
public:
    string name;

    explicit VariableExpr(string name)
        : name(move(name)) {}
};

class BinaryExpr : public Expr {
public:
    unique_ptr<Expr> left;
    TokenType op;
    unique_ptr<Expr> right;

    BinaryExpr(
        unique_ptr<Expr> left,
        TokenType op,
        unique_ptr<Expr> right
    )
        : left(move(left)),
          op(op),
          right(move(right)) {}
};

class TensorCallExpr : public Expr {
public:
    vector<unique_ptr<Expr>> arguments;

    explicit TensorCallExpr(vector<unique_ptr<Expr>> arguments)
        : arguments(move(arguments)) {}
};

class Stmt : public ASTNode {
public:
    virtual ~Stmt() = default;
};

class AssignmentStmt : public Stmt {
public:
    string name;
    unique_ptr<Expr> value;

    AssignmentStmt(string name, unique_ptr<Expr> value)
        : name(move(name)),
          value(move(value)) {}
};

class Program : public ASTNode {
public:
    vector<unique_ptr<Stmt>> statements;
};

}

#endif

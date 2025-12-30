#pragma once
#include <memory>
#include <vector>
#include <string>

struct Node {
    virtual ~Node() = default;
};

struct Expr : Node {};

struct IntegerLiteral : Expr {
    long long value;
    explicit IntegerLiteral(long long v) : value(v) {}
};

enum class BinaryOp { Add, Sub, Mul, Div };

struct BinaryExpr : Expr {
    BinaryOp op;
    std::unique_ptr<Expr> lhs;
    std::unique_ptr<Expr> rhs;
    BinaryExpr(BinaryOp o, std::unique_ptr<Expr> l, std::unique_ptr<Expr> r)
        : op(o), lhs(std::move(l)), rhs(std::move(r)) {}
};

struct Stmt : Node {};

struct ReturnStmt : Stmt {
    std::unique_ptr<Expr> expr;
    explicit ReturnStmt(std::unique_ptr<Expr> e) : expr(std::move(e)) {}
};

struct FunctionDecl : Node {
    std::string name;
    std::vector<std::unique_ptr<Stmt>> body;
    explicit FunctionDecl(std::string n) : name(std::move(n)) {}
};

struct TranslationUnit : Node {
    std::vector<std::unique_ptr<FunctionDecl>> functions;
};

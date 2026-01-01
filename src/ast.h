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

enum class TypeKind { Int, Char };

struct VarDecl : Stmt {
    TypeKind type;
    std::string name;
    std::unique_ptr<Expr> init;
    VarDecl(TypeKind t, std::string n, std::unique_ptr<Expr> i)
        : type(t), name(std::move(n)), init(std::move(i)) {}
};

struct GlobalVarDecl : Node {
    TypeKind type;
    std::string name;
    std::unique_ptr<Expr> init;
    GlobalVarDecl(TypeKind t, std::string n, std::unique_ptr<Expr> i)
        : type(t), name(std::move(n)), init(std::move(i)) {}
};



struct VarRef : Expr {
    std::string name;
    explicit VarRef(std::string n) : name(std::move(n)) {}
};

struct AssignStmt : Stmt {
    std::string name;
    std::unique_ptr<Expr> expr;
    AssignStmt(std::string n, std::unique_ptr<Expr> e) : name(std::move(n)), expr(std::move(e)) {}
};

struct Param : Node {
    TypeKind type;
    std::string name;
    Param(TypeKind t, std::string n) : type(t), name(std::move(n)) {}
};

struct CallExpr : Expr {
    std::string callee;
    std::vector<std::unique_ptr<Expr>> args;
    CallExpr(std::string c, std::vector<std::unique_ptr<Expr>> a) : callee(std::move(c)), args(std::move(a)) {}
};

struct FunctionDecl : Node {
    std::string name;
    std::vector<std::unique_ptr<Param>> params;
    std::vector<std::unique_ptr<Stmt>> body;
    explicit FunctionDecl(std::string n) : name(std::move(n)) {}
};

struct TranslationUnit : Node {
    std::vector<std::unique_ptr<FunctionDecl>> functions;
    std::vector<std::unique_ptr<GlobalVarDecl>> globals;
};

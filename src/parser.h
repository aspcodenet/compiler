#pragma once
#include "lexer.h"
#include "ast.h"
#include <memory>

class Parser {
public:
    explicit Parser(Lexer &lex) : lexer(lex) {}
    std::unique_ptr<TranslationUnit> parse();

private:
    std::unique_ptr<FunctionDecl> parseFunction();
    std::unique_ptr<Stmt> parseStatement();
    std::unique_ptr<ReturnStmt> parseReturn();
    std::unique_ptr<Expr> parseExpr();

    // expression helpers
    std::unique_ptr<Expr> parsePrimary();
    std::unique_ptr<Expr> parseBinaryRhs(int exprPrec, std::unique_ptr<Expr> lhs);

    Lexer &lexer;
};

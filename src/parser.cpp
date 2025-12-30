#include "parser.h"
#include <stdexcept>
#include <iostream>

static void expect(Lexer &lex, TokenKind kind, const char *msg) {
    if (lex.peek().kind != kind) throw std::runtime_error(msg);
}

std::unique_ptr<TranslationUnit> Parser::parse() {
    auto tu = std::make_unique<TranslationUnit>();
    while (lexer.peek().kind != TokenKind::End) {
        tu->functions.push_back(parseFunction());
    }
    return tu;
}

std::unique_ptr<FunctionDecl> Parser::parseFunction() {
    // expect: int IDENT () { return NUMBER; }
    expect(lexer, TokenKind::IntKeyword, "expected 'int'");
    lexer.next();
    if (lexer.peek().kind != TokenKind::Identifier) throw std::runtime_error("expected identifier");
    std::string name = lexer.peek().text;
    lexer.next();
    expect(lexer, TokenKind::LParen, "expected '('");
    lexer.next();
    expect(lexer, TokenKind::RParen, "expected ')'");
    lexer.next();
    expect(lexer, TokenKind::LBrace, "expected '{'");
    lexer.next();
    auto func = std::make_unique<FunctionDecl>(name);
    while (lexer.peek().kind != TokenKind::RBrace && lexer.peek().kind != TokenKind::End) {
        func->body.push_back(parseStatement());
    }
    expect(lexer, TokenKind::RBrace, "expected '}'");
    lexer.next();
    return func;
}

std::unique_ptr<Stmt> Parser::parseStatement() {
    if (lexer.peek().kind == TokenKind::ReturnKeyword) {
        return parseReturn();
    }
    throw std::runtime_error("unsupported statement");
}

std::unique_ptr<ReturnStmt> Parser::parseReturn() {
    expect(lexer, TokenKind::ReturnKeyword, "expected 'return'");
    lexer.next();
    auto e = parseExpr();
    expect(lexer, TokenKind::Semicolon, "expected ';'");
    lexer.next();
    return std::make_unique<ReturnStmt>(std::move(e));
}

static int getPrecedence(TokenKind k) {
    switch (k) {
    case TokenKind::Star:
    case TokenKind::Slash:
        return 20;
    case TokenKind::Plus:
    case TokenKind::Minus:
        return 10;
    default:
        return 0;
    }
}

std::unique_ptr<Expr> Parser::parsePrimary() {
    if (lexer.peek().kind == TokenKind::Number) {
        long long v = lexer.peek().value;
        lexer.next();
        return std::make_unique<IntegerLiteral>(v);
    }
    if (lexer.peek().kind == TokenKind::LParen) {
        lexer.next();
        auto e = parseExpr();
        expect(lexer, TokenKind::RParen, "expected ')'");
        lexer.next();
        return e;
    }
    throw std::runtime_error("unsupported expression");
}

std::unique_ptr<Expr> Parser::parseBinaryRhs(int exprPrec, std::unique_ptr<Expr> lhs) {
    while (true) {
            int tokPrec = getPrecedence(lexer.peek().kind);
        if (tokPrec == 0 || tokPrec < exprPrec) return lhs;
        TokenKind binOp = lexer.peek().kind;
        lexer.next();
        auto rhs = parsePrimary();
        int nextPrec = getPrecedence(lexer.peek().kind);
        if (tokPrec < nextPrec) {
            rhs = parseBinaryRhs(tokPrec + 1, std::move(rhs));
        }
        BinaryOp bop;
        switch (binOp) {
            case TokenKind::Plus: bop = BinaryOp::Add; break;
            case TokenKind::Minus: bop = BinaryOp::Sub; break;
            case TokenKind::Star: bop = BinaryOp::Mul; break;
            case TokenKind::Slash: bop = BinaryOp::Div; break;
            default: throw std::runtime_error("unknown binary operator");
        }
        lhs = std::make_unique<BinaryExpr>(bop, std::move(lhs), std::move(rhs));
    }
}

std::unique_ptr<Expr> Parser::parseExpr() {
    auto lhs = parsePrimary();
    return parseBinaryRhs(0, std::move(lhs));
}

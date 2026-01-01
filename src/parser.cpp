#include "parser.h"
#include <stdexcept>
#include <iostream>

static void expect(Lexer &lex, TokenKind kind, const char *msg) {
    if (lex.peek().kind != kind) throw std::runtime_error(msg);
}

std::unique_ptr<TranslationUnit> Parser::parse() {
    auto tu = std::make_unique<TranslationUnit>();
    std::cerr << "[debug] Parser::parse starting, first token kind=" << static_cast<int>(lexer.peek().kind) << " text='" << lexer.peek().text << "'\n";
    while (lexer.peek().kind != TokenKind::End) {
        if (lexer.peek().kind == TokenKind::IntKeyword || lexer.peek().kind == TokenKind::CharKeyword) {
            // lookahead to decide if this is a function or a global
            Lexer save = lexer;               // copy lexer state for lookahead
            TokenKind tk = lexer.peek().kind; // type token (int/char)
            lexer.next();                     // consume type
            if (lexer.peek().kind == TokenKind::Identifier) {
                lexer.next(); // consume identifier
                if (lexer.peek().kind == TokenKind::LParen) {
                    lexer = save; // restore and parse function
                    tu->functions.push_back(parseFunction());
                    continue;
                }
            }
            // not a function => restore and parse global(s)
            lexer = save;
            lexer.next(); // consume the type token so parseGlobalDecls sees the identifier
            TypeKind t = tk == TokenKind::IntKeyword ? TypeKind::Int : TypeKind::Char;
            auto gdecls = parseGlobalDecls(t);
            for (auto &g : gdecls) tu->globals.push_back(std::move(g));
            continue;
        }
        // otherwise assume function (or error)
        tu->functions.push_back(parseFunction());
    }
    return tu;
}

std::vector<std::unique_ptr<GlobalVarDecl>> Parser::parseGlobalDecls(TypeKind t) {
    std::vector<std::unique_ptr<GlobalVarDecl>> res;
    for (;;) {
        if (lexer.peek().kind != TokenKind::Identifier) throw std::runtime_error("expected identifier in global declaration");
        std::string name = lexer.peek().text;
        lexer.next();
        std::unique_ptr<Expr> init;
        if (lexer.peek().kind == TokenKind::Assign) {
            lexer.next();
            init = parseExpr();
        }
        res.push_back(std::make_unique<GlobalVarDecl>(t, name, std::move(init)));
        if (lexer.peek().kind == TokenKind::Comma) { lexer.next(); continue; }
        break;
    }
    expect(lexer, TokenKind::Semicolon, "expected ';' after global declaration");
    lexer.next();
    return res;
}

std::unique_ptr<FunctionDecl> Parser::parseFunction() {
    // expect: int IDENT () { ... }
    expect(lexer, TokenKind::IntKeyword, "expected 'int'");
    lexer.next();
    if (lexer.peek().kind != TokenKind::Identifier) throw std::runtime_error("expected identifier");
    std::string name = lexer.peek().text;
    lexer.next();
    expect(lexer, TokenKind::LParen, "expected '('");
    lexer.next();
    std::cerr << "[debug] after LParen, token kind=" << static_cast<int>(lexer.peek().kind) << " text='" << lexer.peek().text << "'\n";
    auto func = std::make_unique<FunctionDecl>(name);
    // parse parameter list (maybe empty)
    if (lexer.peek().kind != TokenKind::RParen) {
        func->params = parseParamList();
    }
    std::cerr << "[debug] before expecting RParen, token kind=" << static_cast<int>(lexer.peek().kind) << " text='" << lexer.peek().text << "'\n";
    expect(lexer, TokenKind::RParen, "expected ')'");
    lexer.next();
    expect(lexer, TokenKind::LBrace, "expected '{'");
    lexer.next();
    while (lexer.peek().kind != TokenKind::RBrace && lexer.peek().kind != TokenKind::End) {
        std::cerr << "[debug] parseFunction: next token kind=" << static_cast<int>(lexer.peek().kind) << " text='" << lexer.peek().text << "'\n";
        if (lexer.peek().kind == TokenKind::IntKeyword || lexer.peek().kind == TokenKind::CharKeyword) {
            TypeKind t = lexer.peek().kind == TokenKind::IntKeyword ? TypeKind::Int : TypeKind::Char;
            lexer.next();
            auto decls = parseVarDecls(t);
            for (auto &d : decls) func->body.push_back(std::move(d));
            continue;
        }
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
    if (lexer.peek().kind == TokenKind::Identifier) {
        std::string name = lexer.peek().text;
        lexer.next();
        if (lexer.peek().kind == TokenKind::Assign) {
            lexer.next();
            auto rhs = parseExpr();
            expect(lexer, TokenKind::Semicolon, "expected ';'");
            lexer.next();
            return std::make_unique<AssignStmt>(name, std::move(rhs));
        }
    }
    std::cerr << "[debug] unsupported statement: kind=" << static_cast<int>(lexer.peek().kind) << " text='" << lexer.peek().text << "'\n";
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
    if (lexer.peek().kind == TokenKind::CharLiteral) {
        long long v = lexer.peek().value;
        lexer.next();
        return std::make_unique<IntegerLiteral>(v);
    }
    if (lexer.peek().kind == TokenKind::Identifier) {
        std::string name = lexer.peek().text;
        lexer.next();
        // function call? identifier followed by '('
        if (lexer.peek().kind == TokenKind::LParen) {
            lexer.next();
            auto args = parseArgList();
            expect(lexer, TokenKind::RParen, "expected ')'");
            lexer.next();
            return std::make_unique<CallExpr>(name, std::move(args));
        }
        return std::make_unique<VarRef>(name);
    }
    if (lexer.peek().kind == TokenKind::LParen) {
        lexer.next();
        auto e = parseExpr();
        expect(lexer, TokenKind::RParen, "expected ')'");
        lexer.next();
        return e;
    }
    std::cerr << "[debug] unsupported expression: kind=" << static_cast<int>(lexer.peek().kind) << " text='" << lexer.peek().text << "'\n";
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

std::vector<std::unique_ptr<Stmt>> Parser::parseVarDecls(TypeKind t) {
    std::vector<std::unique_ptr<Stmt>> res;
    for (;;) {
        if (lexer.peek().kind != TokenKind::Identifier) throw std::runtime_error("expected identifier in declaration");
        std::string name = lexer.peek().text;
        lexer.next();
        std::unique_ptr<Expr> init;
        if (lexer.peek().kind == TokenKind::Assign) {
            lexer.next();
            init = parseExpr();
        }
        res.push_back(std::make_unique<VarDecl>(t, name, std::move(init)));
        if (lexer.peek().kind == TokenKind::Comma) { lexer.next(); continue; }
        break;
    }
    expect(lexer, TokenKind::Semicolon, "expected ';'");
    lexer.next();
    return res;
}

std::vector<std::unique_ptr<Param>> Parser::parseParamList() {
    std::vector<std::unique_ptr<Param>> res;
    std::cerr << "[debug] parseParamList: next token kind=" << static_cast<int>(lexer.peek().kind) << " text='" << lexer.peek().text << "'\n";
    for (;;) {
        if (lexer.peek().kind != TokenKind::IntKeyword && lexer.peek().kind != TokenKind::CharKeyword) throw std::runtime_error("expected type in parameter list");
        TypeKind t = lexer.peek().kind == TokenKind::IntKeyword ? TypeKind::Int : TypeKind::Char;
        lexer.next();
        if (lexer.peek().kind != TokenKind::Identifier) throw std::runtime_error("expected parameter name");
        std::string name = lexer.peek().text;
        lexer.next();
        res.push_back(std::make_unique<Param>(t, name));
        if (lexer.peek().kind == TokenKind::Comma) { lexer.next(); continue; }
        break;
    }
    return res;
}

std::vector<std::unique_ptr<Expr>> Parser::parseArgList() {
    std::vector<std::unique_ptr<Expr>> res;
    if (lexer.peek().kind == TokenKind::RParen) return res;
    for (;;) {
        res.push_back(parseExpr());
        if (lexer.peek().kind == TokenKind::Comma) { lexer.next(); continue; }
        break;
    }
    return res;
}

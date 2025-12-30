#pragma once
#include <string>

enum class TokenKind {
    End,
    Identifier,
    IntKeyword,
    ReturnKeyword,
    Number,
    LParen,
    RParen,
    LBrace,
    RBrace,
    Semicolon,
    Comma,
    Plus,
    Minus,
    Star,
    Slash,
    Assign,
    CharKeyword,
    CharLiteral,
    Unknown
};

struct Token {
    TokenKind kind;
    std::string text;
    long long value; // for numbers

    Token(TokenKind k = TokenKind::Unknown, std::string t = "", long long v = 0)
        : kind(k), text(std::move(t)), value(v) {}
};

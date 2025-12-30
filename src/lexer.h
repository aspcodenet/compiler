#pragma once
#include "token.h"
#include <string>
#include <vector>

class Lexer {
public:
    explicit Lexer(const std::string &src);
    const Token &peek() const;
    Token next();

private:
    void skipWhitespace();
    Token lexNumber();
    Token lexIdentOrKeyword();

    std::string src;
    size_t idx = 0;
    Token cur{TokenKind::Unknown, "", 0};
};

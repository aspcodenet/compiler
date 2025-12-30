#include "lexer.h"
#include <cctype>

Lexer::Lexer(const std::string &src) : src(src), idx(0) {
    cur = next();
}

const Token &Lexer::peek() const { return cur; }

Token Lexer::next() {
    skipWhitespace();
    if (idx >= src.size()) {
        cur = Token(TokenKind::End, "");
        return cur;
    }
    char c = src[idx];
    if (std::isalpha(static_cast<unsigned char>(c)) || c == '_') {
        cur = lexIdentOrKeyword();
        return cur;
    }
    if (std::isdigit(static_cast<unsigned char>(c))) {
        cur = lexNumber();
        return cur;
    }
    idx++;
    switch (c) {
    case '(':
        cur = Token(TokenKind::LParen, "(");
        break;
    case ')':
        cur = Token(TokenKind::RParen, ")");
        break;
    case '{':
        cur = Token(TokenKind::LBrace, "{");
        break;
    case '}':
        cur = Token(TokenKind::RBrace, "}");
        break;
    case ';':
        cur = Token(TokenKind::Semicolon, ";");
        break;
    case ',':
        cur = Token(TokenKind::Comma, ",");
        break;
    case '+':
        cur = Token(TokenKind::Plus, "+");
        break;
    case '-':
        cur = Token(TokenKind::Minus, "-");
        break;
    case '*':
        cur = Token(TokenKind::Star, "*");
        break;
    case '/':
        cur = Token(TokenKind::Slash, "/");
        break;
    case '=':
        cur = Token(TokenKind::Assign, "=");
        break;
    case '\'': {
        // char literal: single character or escaped char
        if (idx >= src.size()) { cur = Token(TokenKind::Unknown, ""); break; }
        char ch = src[idx++];
        if (ch == '\\' && idx < src.size()) {
            char esc = src[idx++];
            switch (esc) {
                case 'n': ch = '\n'; break;
                case 't': ch = '\t'; break;
                case '\\': ch = '\\'; break;
                case '\'': ch = '\''; break;
                default: ch = esc; break;
            }
        }
        // consume optional closing quote
        if (idx < src.size() && src[idx] == '\'') idx++;
        cur = Token(TokenKind::CharLiteral, std::string(1, ch), static_cast<long long>(static_cast<unsigned char>(ch)));
        break; }
    default:
        cur = Token(TokenKind::Unknown, std::string(1, c));
        break;
    }
    return cur;
}

void Lexer::skipWhitespace() {
    while (idx < src.size()) {
        char c = src[idx];
        if (std::isspace(static_cast<unsigned char>(c))) {
            idx++;
            continue;
        }
        if (c == '/' && idx + 1 < src.size() && src[idx + 1] == '/') {
            // line comment
            idx += 2;
            while (idx < src.size() && src[idx] != '\n') idx++;
            continue;
        }
        break;
    }
}

Token Lexer::lexNumber() {
    size_t start = idx;
    long long val = 0;
    while (idx < src.size() && std::isdigit(static_cast<unsigned char>(src[idx]))) {
        val = val * 10 + (src[idx] - '0');
        idx++;
    }
    return Token(TokenKind::Number, src.substr(start, idx - start), val);
}

Token Lexer::lexIdentOrKeyword() {
    size_t start = idx;
    while (idx < src.size() && (std::isalnum(static_cast<unsigned char>(src[idx])) || src[idx] == '_')) idx++;
    std::string s = src.substr(start, idx - start);
    if (s == "int") return Token(TokenKind::IntKeyword, s);
    if (s == "return") return Token(TokenKind::ReturnKeyword, s);
    if (s == "char") return Token(TokenKind::CharKeyword, s);
    return Token(TokenKind::Identifier, s);
}

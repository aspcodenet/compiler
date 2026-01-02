#pragma once
#include "ast.h"
#include <string>
#include <unordered_map>
#include <sstream>

struct SymInfo { int offset; TypeKind type; int size; };
using SymMap = std::unordered_map<std::string, SymInfo>;

class CodeGen {
public:
    CodeGen() = default;
    std::string generate(const TranslationUnit &tu);

    void emitData(const TranslationUnit &tu, std::unordered_map<std::string, const GlobalVarDecl *> &gmap, std::ostringstream &out);

private:
    void emitExpr(const Expr *e, std::ostringstream &out, const SymMap &sym, const std::unordered_map<std::string, const GlobalVarDecl*> &gmap) const;
};

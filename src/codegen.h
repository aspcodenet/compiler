#pragma once
#include "ast.h"
#include <string>
#include <unordered_map>
#include <sstream>

enum class Arch { X86, X86_64 };

struct SymInfo { int offset; TypeKind type; int size; };
using SymMap = std::unordered_map<std::string, SymInfo>;

class CodeGen {
public:
    explicit CodeGen(Arch arch) : arch(arch) {}
    std::string generate(const TranslationUnit &tu);

private:
    void emitExpr(const Expr *e, std::ostringstream &out, const SymMap &sym, const std::unordered_map<std::string, const GlobalVarDecl*> &gmap) const;
    Arch arch;
};

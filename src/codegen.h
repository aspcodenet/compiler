#pragma once
#include "ast.h"
#include <string>

enum class Arch { X86, X86_64 };

class CodeGen {
public:
    explicit CodeGen(Arch arch) : arch(arch) {}
    std::string generate(const TranslationUnit &tu);

private:
    void emitExpr(const Expr *e, std::ostringstream &out) const;
    Arch arch;
};

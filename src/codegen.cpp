#include "codegen.h"
#include <sstream>
#include <stdexcept>

void CodeGen::emitExpr(const Expr *e, std::ostringstream &out) const {
    if (auto lit = dynamic_cast<const IntegerLiteral*>(e)) {
        out << "    mov eax, " << lit->value << "\n";
        return;
    }
    if (auto bin = dynamic_cast<const BinaryExpr*>(e)) {
        // evaluate lhs -> eax
        emitExpr(bin->lhs.get(), out);
        out << "    push eax\n";
        // evaluate rhs -> eax
        emitExpr(bin->rhs.get(), out);
        // pop lhs into ebx
        out << "    pop ebx\n";
        switch (bin->op) {
            case BinaryOp::Add:
                out << "    add ebx, eax\n";
                out << "    mov eax, ebx\n";
                break;
            case BinaryOp::Sub:
                out << "    sub ebx, eax\n";
                out << "    mov eax, ebx\n";
                break;
            case BinaryOp::Mul:
                out << "    imul ebx, eax\n";
                out << "    mov eax, ebx\n";
                break;
            case BinaryOp::Div:
                out << "    mov ecx, eax\n"; // rhs
                out << "    mov eax, ebx\n"; // lhs
                out << "    cdq\n";         // sign-extend eax -> edx
                out << "    idiv ecx\n";
                break;
        }
        return;
    }
    throw std::runtime_error("unsupported expression for codegen");
}

std::string CodeGen::generate(const TranslationUnit &tu) {
    std::ostringstream out;
    out << ".intel_syntax noprefix\n";
    out << ".global main\n";
    for (const auto &f : tu.functions) {
        if (f->name != "main") throw std::runtime_error("only 'main' supported in this demo");
        out << "main:\n";
        // find return statement
        if (f->body.empty()) throw std::runtime_error("empty function body");
        auto *ret = dynamic_cast<ReturnStmt*>(f->body.back().get());
        if (!ret) throw std::runtime_error("expected return statement");
        emitExpr(ret->expr.get(), out);
        out << "    ret\n";
    }
    return out.str();
}

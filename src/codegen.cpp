#include "codegen.h"
#include <sstream>
#include <stdexcept>

void CodeGen::emitExpr(const Expr *e, std::ostringstream &out, const SymMap &sym, const std::unordered_map<std::string, const GlobalVarDecl*> &gmap) const {
    auto ax = (arch == Arch::X86_64) ? "rax" : "eax";
    auto bx = (arch == Arch::X86_64) ? "rbx" : "ebx";
    auto cx = (arch == Arch::X86_64) ? "rcx" : "ecx";

    if (auto lit = dynamic_cast<const IntegerLiteral*>(e)) {
        out << "    mov " << ax << ", " << lit->value << "\n";
        return;
    }
    if (auto vref = dynamic_cast<const VarRef*>(e)) {
// first try locals/params
        auto it = sym.find(vref->name);
        if (it != sym.end()) {
            auto info = it->second;
            if (info.type == TypeKind::Int) {
                if (arch == Arch::X86_64) out << "    movsxd rax, DWORD PTR [rbp - " << info.offset << "]\n";
                else out << "    mov eax, DWORD PTR [ebp - " << info.offset << "]\n";
            } else {
                // load into eax then sign-extend to rax on x86_64
                out << "    movsx eax, BYTE PTR [" << (arch == Arch::X86_64 ? "rbp - " : "ebp - ") << info.offset << "]\n";
                if (arch == Arch::X86_64) out << "    movsxd rax, eax\n";
            }
            return;
        }
        // then try globals
        auto git = gmap.find(vref->name);
        if (git != gmap.end()) {
            auto g = git->second;
            if (g->type == TypeKind::Int) {
                if (arch == Arch::X86_64) {
                    out << "    movsxd rax, DWORD PTR " << g->name << "[rip]\n";
                } else {
                    out << "    mov eax, DWORD PTR " << g->name << "\n";
                }
            } else {
                // char global
                if (arch == Arch::X86_64) {
                    out << "    movsx rax, BYTE PTR " << g->name << "[rip]\n";
                } else {
                    out << "    movsx eax, BYTE PTR " << g->name << "\n";
                }
            }
            return;
        }
        throw std::runtime_error("unknown variable: " + vref->name);
    }
    if (auto call = dynamic_cast<const CallExpr*>(e)) {
        // simple calling convention support
        size_t nargs = call->args.size();
        // x86_64 Windows: RCX, RDX, R8, R9 (32-bit args in ecx/edx/r8d/r9d), extra args pushed right-to-left (8-byte slots)
        // x86 cdecl: push args right-to-left (4-byte slots)
        // evaluate args right-to-left so pushes work naturally
        for (int i = (int)nargs - 1; i >= 0; --i) {
            emitExpr(call->args[i].get(), out, sym, gmap);
            if (arch == Arch::X86_64) {
                if (i >= 4) {
                    // push 64-bit slot, value in rax
                    out << "    push " << ((arch == Arch::X86_64) ? "rax" : "eax") << "\n";
                } else {
                    // move into register (32-bit)
                    const char *regs32[4] = {"ecx","edx","r8d","r9d"};
                    out << "    mov " << regs32[i] << ", " << ((arch == Arch::X86_64) ? "eax" : "eax") << "\n";
                }
            } else {
                // x86: push 32-bit
                out << "    push eax\n";
            }
        }
        // call
        out << "    call " << call->callee << "\n";
        // cleanup
        if (arch == Arch::X86_64) {
            int pushed = (nargs > 4) ? (int)(nargs - 4) : 0;
            if (pushed > 0) out << "    add rsp, " << (pushed * 8) << "\n";
        } else {
            if (nargs > 0) out << "    add esp, " << (nargs * 4) << "\n";
        }
        // return value in eax/rax already
        return;
    }

    if (auto bin = dynamic_cast<const BinaryExpr*>(e)) {
        // evaluate lhs -> ax
        emitExpr(bin->lhs.get(), out, sym, gmap);
        out << "    push " << ax << "\n";
        // evaluate rhs -> ax
        emitExpr(bin->rhs.get(), out, sym, gmap);
        // pop lhs into bx
        out << "    pop " << bx << "\n";
        switch (bin->op) {
            case BinaryOp::Add:
                out << "    add " << bx << ", " << ax << "\n";
                out << "    mov " << ax << ", " << bx << "\n";
                break;
            case BinaryOp::Sub:
                out << "    sub " << bx << ", " << ax << "\n";
                out << "    mov " << ax << ", " << bx << "\n";
                break;
            case BinaryOp::Mul:
                out << "    imul " << bx << ", " << ax << "\n";
                out << "    mov " << ax << ", " << bx << "\n";
                break;
            case BinaryOp::Div:
                out << "    mov " << cx << ", " << ax << "\n"; // rhs
                out << "    mov " << ax << ", " << bx << "\n"; // lhs
                if (arch == Arch::X86_64) out << "    cqo\n"; else out << "    cdq\n";
                out << "    idiv " << cx << "\n";
                break;
        }
        return;
    }
    throw std::runtime_error("unsupported expression for codegen");
}

std::string CodeGen::generate(const TranslationUnit &tu) {
    std::ostringstream out;
    out << ".intel_syntax noprefix\n";

    std::unordered_map<std::string, const GlobalVarDecl*> gmap;
    for (auto &g : tu.globals) gmap[g->name] = g.get();


        // emit data
    if (!tu.globals.empty()) {
        out << ".data\n";
        for (auto &g : tu.globals) {
            out << ".global " << g->name << "\n";
            out << g->name << ":\n";
            if (g->init) {
                auto lit = dynamic_cast<IntegerLiteral*>(g->init.get());
                if (!lit) throw std::runtime_error("global initializer must be literal");
                if (g->type == TypeKind::Int) out << "    .long " << lit->value << "\n";
                else out << "    .byte " << (lit->value & 0xff) << "\n";
            } else {
                // option A: reserve in .bss/.comm:
                out << "    .long 0\n"; // simplest, always in .data
                // or: out << ".comm " << g->name << ", " << (g->type==TypeKind::Int?4:1) << ", " << (g->type==TypeKind::Int?4:1) << "\n";
            }
        }
    }

    // switch back to text section before emitting functions
    out << ".text\n";

    for (const auto &f : tu.functions) {
        out << ".global " << f->name << "\n";
        out << f->name << ":\n";
        // collect parameters and local variables and assign stack offsets
        SymMap sym;
        int offset = 0; // grow offsets in bytes
        // parameters first
        for (const auto &p : f->params) {
            int naturalSize = p->type == TypeKind::Int ? 4 : 1;
            if (naturalSize == 4) {
                int pad = (4 - (offset % 4)) % 4;
                offset += pad;
                offset += 4;
                sym[p->name] = SymInfo{offset, p->type, naturalSize};
            } else {
                offset += 1;
                sym[p->name] = SymInfo{offset, p->type, naturalSize};
            }
        }
        // then locals
        for (const auto &s : f->body) {
            if (auto vd = dynamic_cast<VarDecl*>(s.get())) {
                int naturalSize = vd->type == TypeKind::Int ? 4 : 1;
                if (naturalSize == 4) {
                    int pad = (4 - (offset % 4)) % 4;
                    offset += pad;
                    offset += 4;
                    sym[vd->name] = SymInfo{offset, vd->type, naturalSize};
                } else {
                    offset += 1;
                    sym[vd->name] = SymInfo{offset, vd->type, naturalSize};
                }
            }
        }
        int total = ((offset + 15) / 16) * 16; // align to 16
        // prologue
        if (arch == Arch::X86_64) {
            out << "    push rbp\n";
            out << "    mov rbp, rsp\n";
            if (total > 0) out << "    sub rsp, " << total << "\n";
            // move parameters from registers/stack into locals (support up to 4 params)
            for (size_t i = 0; i < f->params.size(); ++i) {
                auto &p = f->params[i];
                auto info = sym.at(p->name);
                int off = info.offset;
                if (i >= 4) throw std::runtime_error("more than 4 parameters not supported for x86_64 yet");
                const char *regs32[4] = {"ecx","edx","r8d","r9d"};
                const char *regs8[4] = {"cl","dl","r8b","r9b"};
                if (p->type == TypeKind::Int) out << "    mov DWORD PTR [rbp - " << off << "], " << regs32[i] << "\n";
                else out << "    mov BYTE PTR [rbp - " << off << "], " << regs8[i] << "\n";
            }
        } else {
            out << "    push ebp\n";
            out << "    mov ebp, esp\n";
            if (total > 0) out << "    sub esp, " << total << "\n";
            // params are at [ebp + 8 + 4*i]
            for (size_t i = 0; i < f->params.size(); ++i) {
                auto &p = f->params[i];
                auto info = sym.at(p->name);
                int off = info.offset;
                if (p->type == TypeKind::Int) out << "    mov eax, DWORD PTR [ebp + " << (8 + 4*i) << "]\n";
                else out << "    mov al, BYTE PTR [ebp + " << (8 + 4*i) << "]\n";
                if (p->type == TypeKind::Int) out << "    mov DWORD PTR [ebp - " << off << "], eax\n";
                else out << "    mov BYTE PTR [ebp - " << off << "], al\n";
            }
        }
        // emit statements
        for (const auto &s : f->body) {
            if (auto vd = dynamic_cast<VarDecl*>(s.get())) {
                if (vd->init) {
                    emitExpr(vd->init.get(), out, sym, gmap);
                    auto info = sym.at(vd->name);
                    int off = info.offset;
                    if (info.type == TypeKind::Int) {
                        if (arch == Arch::X86_64) out << "    mov DWORD PTR [rbp - " << off << "], eax\n";
                        else out << "    mov DWORD PTR [ebp - " << off << "], eax\n";
                    } else {
                        if (arch == Arch::X86_64) out << "    mov BYTE PTR [rbp - " << off << "], al\n";
                        else out << "    mov BYTE PTR [ebp - " << off << "], al\n";
                    }
                }
            } else if (auto as = dynamic_cast<AssignStmt*>(s.get())) {
                auto it = sym.find(as->name);
                if (it != sym.end()) {
                    emitExpr(as->expr.get(), out, sym, gmap);
                    auto info = it->second;
                    int off = info.offset;
                    if (info.type == TypeKind::Int) {
                        if (arch == Arch::X86_64) out << "    mov DWORD PTR [rbp - " << off << "], eax\n";
                        else out << "    mov DWORD PTR [ebp - " << off << "], eax\n";
                    } else {
                        if (arch == Arch::X86_64) out << "    mov BYTE PTR [rbp - " << off << "], al\n";
                        else out << "    mov BYTE PTR [ebp - " << off << "], al\n";
                    }
                } else {
                    auto git = gmap.find(as->name);
                    if (git == gmap.end()) throw std::runtime_error("assign to unknown variable: " + as->name);
                    emitExpr(as->expr.get(), out, sym, gmap);
                    auto g = git->second;
                    if (g->type == TypeKind::Int) {
                        if (arch == Arch::X86_64) out << "    mov DWORD PTR " << g->name << "[rip], eax\n";
                        else out << "    mov DWORD PTR " << g->name << ", eax\n";
                    } else {
                        if (arch == Arch::X86_64) out << "    mov BYTE PTR " << g->name << "[rip], al\n";
                        else out << "    mov BYTE PTR " << g->name << ", al\n";
                    }
                }
            } else if (auto ret = dynamic_cast<ReturnStmt*>(s.get())) {
                emitExpr(ret->expr.get(), out, sym, gmap);
                // epilogue
                if (arch == Arch::X86_64) {
                    if (total > 0) out << "    add rsp, " << total << "\n";
                    out << "    pop rbp\n";
                    out << "    ret\n";
                } else {
                    if (total > 0) out << "    add esp, " << total << "\n";
                    out << "    pop ebp\n";
                    out << "    ret\n";
                }
            }
        }
    }
    return out.str();
}

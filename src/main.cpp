#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include "lexer.h"
#include "parser.h"
#include "codegen.h"

int main(int argc, char **argv) {
    if (argc < 2) {
        std::cerr << "usage: c0 <input.c> [-o out.s]\n";
        return 1;
    }
    std::string inputPath;
    std::string outPath = "out.s";
    inputPath = argv[1];
    for (int i = 2; i < argc; ++i) {
        std::string a = argv[i];
        if (a == "-o" && i + 1 < argc) {
            outPath = argv[++i];
        }
    }

    std::ifstream in(inputPath);
    if (!in) { std::cerr << "could not open " << inputPath << '\n'; return 1; }
    std::stringstream ss;
    ss << in.rdbuf();
    std::string src = ss.str();

    try {
        Lexer lex(src);
        Parser p(lex);
        auto tu = p.parse();
        CodeGen cg;
        std::string asmOut = cg.generate(*tu);
        std::ofstream out(outPath);
        out << asmOut;
        std::cout << "wrote " << outPath << '\n';
    } catch (const std::exception &e) {
        std::cerr << "error: " << e.what() << '\n';
        return 1;
    }

    return 0;
}

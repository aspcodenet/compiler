#include <iostream>
#include <fstream>
#include "lexer.h"

int main(int argc, char **argv) {
    if (argc < 2) { std::cerr << "usage: dump_tokens <file>\n"; return 1; }
    std::ifstream in(argv[1]);
    if (!in) { std::cerr << "could not open " << argv[1] << '\n'; return 1; }
    std::string s((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
    Lexer lex(s);
    while (lex.peek().kind != TokenKind::End) {
        auto t = lex.next();
        std::cout << "kind=" << static_cast<int>(t.kind) << " text='" << t.text << "' value=" << t.value << "\n";
    }
    std::cout << "kind=" << static_cast<int>(lex.peek().kind) << " text=''\n";
    return 0;
}
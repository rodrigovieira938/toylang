#include <iostream>
#include <lexer/unicode/utf8/stream.hpp>
#include <lexer/lexer.hpp>

int main() {
    try {
        auto tokens = toylang::lexing::lex("// This is asdds 1234 567.890 \"hello world\"'a'\n1234\n /* This is a multi\n-line comment */\"after multiline comment\"");
        for (const auto& token : tokens) {
            std::cout << "Token: \"" << token.text << "\" at line " << token.line << ", column " << token.column << '\n';
        }
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
    }
    return 0;
}
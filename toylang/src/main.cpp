#include <iostream>
#include <lexer/unicode/utf8/stream.hpp>
#include <lexer/lexer.hpp>
#include <parser/parser.hpp>
int main() {
    for(int i = 0; i < 12; i++) {
        std::cout << '-';
    }
    std::cout << std::endl;

    std::cout << "Registered Parsers:\n";
    for(auto& parser : toylang::parsing::_::parsers) {
        std::cout << "\t" << parser->getName() << "\n";
    }

    for(int i = 0; i < 12; i++) {
        std::cout << '-';
    }
    std::cout << std::endl;
    try {
        auto tokens = toylang::lexing::lex("// This is asdds 1234 567.890 \"hello world\"'a'\n1234\n /* This is a multi\n-line comment */\"after multiline comment\"");
        for (const auto& token : tokens) {
            std::cout << "Token: \"" << token.text << "\" at line " << token.line << ", column " << token.column << '\n';
        }
        toylang::parsing::ParsingResult res = toylang::parsing::parse(tokens);
        res.node->print();
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
    }

    return 0;
}
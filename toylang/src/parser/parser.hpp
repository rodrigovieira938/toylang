#pragma once

#include <memory>
#include <stdexcept>
#include <vector>
#include <lexer/lexer.hpp>
#include <parser/ast.hpp>

namespace toylang::parsing {
    class IParser;

    namespace _ {
        inline std::vector<std::unique_ptr<IParser>> parsers;
    };
    struct ParsingResult {
        std::shared_ptr<ast::Node> node;
        bool success;
        //Position after parsing relative to input
        size_t position;  
    };
    class IParser {
    public:
        virtual ~IParser() = default;
        /*
            <summary>Check whether the parser is in a valid state to continue parsing the object, and if consumes all the tokens for the object</summary>
            <returns> true if the parser is in a valid state and has consumed all the tokens for the object, false otherwise </returns>
        */
        virtual std::string_view getName() {return "<Unknowed>";}
        virtual ParsingResult parse() = 0;
    private:
        friend ParsingResult parse(const std::vector<lexing::Token>&);
        //Acts the same as a constructor
        virtual void setState(std::span<const lexing::Token> tokens) {}
        //From the current token until eof
        std::span<const lexing::Token> mTokens;
        size_t mPosition = 0;
    };
    template<typename T>
    class ParserRegistry {
    public:
        ParserRegistry() {
            _::parsers.push_back(std::make_unique<T>());
        }    
    };


    inline ParsingResult parse(const std::vector<lexing::Token>& tokens) {
        std::shared_ptr<ast::Program> program = std::make_shared<ast::Program>();
        std::span<const lexing::Token> tokens_span(tokens);
        for(auto& parser : _::parsers) {
            parser->setState(tokens_span);
            //success only means that the tokens were consumed or else and exception is thrown
            auto res = parser->parse();
            if(res.success) {
                tokens_span = tokens_span.subspan(res.position);

                if(res.node == nullptr) {
                    throw std::runtime_error("Unexpected state!");
                }
                program->nodes.push_back(res.node);
            }
        }
        return ParsingResult{program, true};
    }
}
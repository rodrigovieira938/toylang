#pragma once

#include <memory>
#include <stdexcept>
#include <vector>
#include <lexer/lexer.hpp>
#include <parser/ast.hpp>

namespace toylang::parsing {
    namespace exceptions {
        class ParserException : public std::exception {
        public:
            explicit ParserException(const std::string& message, size_t column, size_t line)
                : message(message), column(column), line(line)
            {}

            [[nodiscard]]
            const char* what() const noexcept override
            {
                return message.c_str();
            }

            std::string message;
            size_t column, line;
        };
        class LexerUnexpectedTokenException : public ParserException {
        public:
            explicit LexerUnexpectedTokenException(lexing::Token t)
                : ParserException(
                    std::format("Unexpected token: \"{}\" (Token::{}) ", 
                        t.text, lexing::Token::kindToString(t.kind)),
                    t.column, t.line          
                )
            {}
        
            lexing::Token token;
        };
    }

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
    protected:
        //get current and advance
        lexing::Token get() {
            if(mPosition >= mTokens.size()) {
                return {};
            }
            return mTokens[mPosition++];
        }
        lexing::Token prev() {
            if(mPosition <= 0) {
                return {};
            }
            return mTokens[--mPosition];
        }
        lexing::Token current() {
            if(mPosition >= mTokens.size()) {
                return {};
            }
            return mTokens[mPosition];
        }
        void advance(int i = 1) {
            mPosition+=i;
        }
    private:
        friend ParsingResult parse(const std::vector<lexing::Token>&);
        

        //Acts the same as a constructor
        virtual void setState(std::span<const lexing::Token> tokens) {
            mTokens = tokens;
            mPosition = 0;
        }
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
        while(tokens_span.size() > 0) {
            bool foundParser = false;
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
                    foundParser = true;
                    break;
                }
            }
            if(!foundParser) {
                throw exceptions::LexerUnexpectedTokenException(tokens_span[0]);
            }
        }
        return ParsingResult{program, true};
    }
}
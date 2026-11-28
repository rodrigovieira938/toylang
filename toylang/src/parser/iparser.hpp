#pragma once

#include <memory>
#include <vector>
#include <lexer/lexer.hpp>

namespace toylang::parsing {
    class IParser;

    namespace _ {
        static std::vector<std::unique_ptr<IParser>> parsers;
    };
    class IParser {
    public:
        /*
            <summary>Check whether the parser is in a valid state to continue parsing the object, and if consumes all the tokens for the object</summary>
            <returns> true if the parser is in a valid state and has consumed all the tokens for the object, false otherwise </returns>
        */
        virtual std::string_view getName() {return "<Unknowed>";}
        virtual bool parse() = 0;
    private:
        //Acts the same as a constructor
        virtual void setState(std::span<const lexing::Token> tokens);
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


    inline void parse() {
        for(auto& parser : _::parsers) {
            parser->parse();
        }
    }
}
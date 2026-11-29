#pragma once

#include "lexer/unicode/utf8/stream.hpp"
#include <cstdio>
#include <initializer_list>
#include <string>
#include <string_view>
#include <vector>
#include <format>
namespace toylang::lexing {
    namespace exceptions {
        class LexerException : public std::exception {
        public:
            explicit LexerException(const std::string& message, size_t column, size_t line)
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
        class LexerUnexpectedCharacterException : public LexerException {
        public:
            explicit LexerUnexpectedCharacterException(unicode::rune c, size_t column, size_t line)
                : LexerException(std::format("Unexpected character: {} ({})", (char)c, c<=0xFFFF ? std::format("U+{:04X}", (uint32_t)c) : std::format("U+{:08X}", (uint32_t)c)), column, line)
            {}
        
        unicode::rune rune;
        };
        class LexerUnexpectedEOFExceotion : public LexerException {
        public:
            explicit LexerUnexpectedEOFExceotion(size_t column, size_t line)
                : LexerException("Unexpected end of file", column, line)
            {}
        
        };
    }
    struct Token {
        enum Kind {
            END_OF_FILE,
            IDENTIFIER,
            INTEGER,
            KEYWORD,
            FLOAT,
            STRING,
            CHAR,
            SYMBOL
        };
        static std::string_view kindToString(Kind k) {
            switch(k) {
            case END_OF_FILE:
                return "END_OF_FILE";
            case IDENTIFIER:
                return "IDENTIFIER";
            case INTEGER:
                return "INTEGER";
            case KEYWORD:
                return "KEYWORD";
            case FLOAT:
                return "FLOAT";
            case STRING:
                return "STRING";
            case CHAR:
                return "CHAR";
            case SYMBOL:
                return "SYMBOL";
            }
            return "<UNKNOWNED>";
        }

        bool is(Kind kind, std::string_view text) {
            return this->kind == kind && this->text == text; 
        }
        bool is(Kind kind) {
            return this->kind == kind;
        }
        bool isAny(Kind kind, std::initializer_list<std::string_view> list) {
            bool r = this->kind == kind;
            if(!r) return false;
            for(auto str : list) {
                if(this->text == str) {
                   return true; 
                }
            }
            return false;
        }

        Kind kind;
        std::string_view text;
        size_t line = 0, column = 0;
        std::string source = "";
    };

    // <returns> List of tokens. Every token has a string_view pointing to the source text (so keep it alive)! </returns>
    std::vector<Token> lex(std::string_view src);
}
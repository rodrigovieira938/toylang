#pragma once

#include "lexer/unicode/utf8/stream.hpp"
#include <cstdio>
#include <string>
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
        class LexerUnexpectedEOF : public LexerException {
        public:
            explicit LexerUnexpectedEOF(size_t column, size_t line)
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
            CHAR
        };
        Kind kind;
        std::string_view text;
        size_t line = 0, column = 0;
        std::string source = "";
    };

    // <returns> List of tokens. Every token has a string_view pointing to the source text (so keep it alive)! </returns>
    std::vector<Token> lex(std::string_view src);
}
#include "lexer.hpp"
#include "lexer/unicode/utf8/stream.hpp"
#include <iostream>

using namespace toylang::lexing::unicode;

namespace toylang::lexing {
    namespace utils {
        bool is_whitespace(rune c) {
            return c == ' ' || c == '\t' || c == '\n' || c == '\r';
        }
        bool is_digit(rune c) {
            return c >= '0' && c <= '9';
        }
        bool is_alpha(rune c) {
            return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
        }
        bool is_alnum(rune c) {
            return is_alpha(c) || is_digit(c);
        }
    }
    std::vector<Token> lex(std::string_view src) {
        auto stream = utf8::stream(src);
        std::vector<Token> tokens;
        uint32_t lineNumber = 1;

        for (auto start = stream.position(); !stream.eof(); start = stream.position()) {
            auto rune = stream.get().value();
            if(utils::is_alpha(rune)) {
                while((utils::is_alnum(rune) || rune == '_') && !stream.eof()) {
                    rune = stream.get().value_or(0); //FIXME: should this 0 be something else? maybe throw an exception?
                }
                if(!stream.eof()) 
                    stream.rewind(); // Rewind one rune to not consume the non-alphanumeric character
                auto end = stream.position();
                tokens.push_back(Token{
                    .kind = Token::Kind::IDENTIFIER,
                    .text = src.substr(start, end - start),
                    .line = lineNumber,
                    .column = start,
                    .source = "" //TODO: should be the canonical filename
                });
            } else if (utils::is_digit(rune)) {   
                while(utils::is_digit(rune) && !stream.eof()) {
                    rune = stream.get().value_or(0); //FIXME: should this 0 be something else? maybe throw an exception?
                }
                if(rune == '.') { // Check for decimal point
                    rune = stream.get().value_or(0);
                    while(utils::is_digit(rune) && !stream.eof()) {
                        rune = stream.get().value_or(0); //FIXME: should this 0 be something else? maybe throw an exception?
                    }
                    if(!stream.eof()) 
                        stream.rewind();
                } else if(!stream.eof()) {
                    stream.rewind(); // Rewind one rune to not consume the non-digit character
                }
                auto end = stream.position();
                tokens.push_back(Token{
                    .kind = Token::Kind::INTEGER,
                    .text = src.substr(start, end - start),
                    .line = lineNumber,
                    .column = start,
                    .source = "" //TODO: should be the canonical filename
                });
            } else if (utils::is_whitespace(rune)) {                
                if(rune == '\n') {
                    lineNumber++;
                }
            } else if(rune == '"') { //TODO: handle escape sequences (maybe i wont until selfhosting)
                rune = stream.get().value_or(0);
                while(rune != '"') {
                    if(stream.eof()) {
                        throw exceptions::LexerUnexpectedEOF(stream.position(), lineNumber);
                    }
                    rune = stream.get().value_or(0); //FIXME: should this 0 be something else? maybe throw an exception?
                }
                auto end = stream.position();
                tokens.push_back(Token{
                    .kind = Token::Kind::STRING,
                    .text = src.substr(start+1 /*skip opening quote*/, end - start-2/*skip closing quote + next character*/),
                    .line = lineNumber,
                    .column = start,
                    .source = "" //TODO: should be the canonical filename
                });
            } else if(rune =='\'') {
                rune = stream.get().value_or(0);
                if(stream.eof()) {
                    throw exceptions::LexerUnexpectedEOF(stream.position(), lineNumber);
                }
                auto charValue = rune;
                rune = stream.get().value_or(0);
                if(rune != '\'') {
                    throw exceptions::LexerUnexpectedCharacterException(rune, stream.position(), lineNumber);
                }
                auto end = stream.position();
                tokens.push_back(Token{
                    .kind = Token::Kind::CHAR,
                    .text = src.substr(start+1 /*skip opening quote*/, end - start-2/*skip closing quote + next character*/),
                    .line = lineNumber,
                    .column = start,
                    .source = "" //TODO: should be the canonical filename
                });
            } else if(rune == '/') {
                // Handle comments
                rune = stream.get().value_or(0);
                if(rune == '/') {
                    // Single-line comment
                    while(rune != '\n' && !stream.eof()) {
                        rune = stream.get().value_or(0);
                    }
                } else if(rune == '*') {
                    while(true) {
                        rune = stream.get().value_or(0);
                        if(stream.eof()) {
                            throw exceptions::LexerUnexpectedEOF(stream.position(), lineNumber);
                        }
                        if(rune == '*') {
                            rune = stream.get().value_or(0);
                            if(rune == '/') {
                                break; // End of multi-line comment
                            } else {
                                stream.rewind(); // Rewind one rune to not consume the non-slash character
                            }
                        }
                    }
                } else {
                    throw exceptions::LexerUnexpectedCharacterException(rune, stream.position(), lineNumber);
                }
            } else {
                throw exceptions::LexerUnexpectedCharacterException(rune, stream.position(), lineNumber);
            }

        }
        return tokens;
    }
}
#pragma once
#include "lexer/lexer.hpp"
#include <parser/expressions/common.hpp>
#include <parser/parser.hpp>

namespace toylang::parsing {
    namespace ast::expressions {
        class PrimaryExpression : public ExpressionNode {
        };
        class PrimaryExpressionSingleToken : public PrimaryExpression{
        public:
            PrimaryExpressionSingleToken(lexing::Token t) : token(t) {}

            lexing::Token token;

            void printTo(std::ostream& os, int indent = 0) const override {
                for(int i = 0; i < indent; i++) {
                    os << "\t";
                }
                os << "ast::expression::PrimaryExpressionSingleToken(" << "\"" << token.text << "\"" << "(Token::" << lexing::Token::kindToString(token.kind) <<  "))\n";
            }
        };
    }
    namespace parsers::expressions {
        class PrimaryExpressionParser : public IParser {
        public:
            virtual std::string_view getName() override { return "expressions::PrimaryExpressionParser"; }
            ParsingResult parse() override;
        };
    }

};
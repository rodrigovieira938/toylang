#include "primary_expression.hpp"
#include "lexer/lexer.hpp"

namespace toylang::parsing {
    ParserRegistry<parsers::expressions::PrimaryExpressionParser> primary_expression_parser_registry;

    namespace parsers::expressions {
        ParsingResult PrimaryExpressionParser::parse() {
            if(current().is(lexing::Token::IDENTIFIER)) {
                return {
                    std::make_shared<ast::expressions::PrimaryExpressionSingleToken>(current()), true, 1
                };
            }

            /*
             * Literals
             */
            else if(current().is(lexing::Token::INTEGER)) {
                return {
                    std::make_shared<ast::expressions::PrimaryExpressionSingleToken>(current()), true, 1
                };
            }
            else if(current().is(lexing::Token::FLOAT)) {
                return {
                    std::make_shared<ast::expressions::PrimaryExpressionSingleToken>(current()), true, 1
                };
            }
            else if(current().is(lexing::Token::STRING)) {
                return {
                    std::make_shared<ast::expressions::PrimaryExpressionSingleToken>(current()), true, 1
                };
            }
            else if(current().is(lexing::Token::CHAR)) {
                return {
                    std::make_shared<ast::expressions::PrimaryExpressionSingleToken>(current()), true, 1
                };
            } else if(current().isAny(lexing::Token::KEYWORD, {"true", "false", "nil"})) {
                return {
                    std::make_shared<ast::expressions::PrimaryExpressionSingleToken>(current()), true, 1
                };
            } //TODO: function_literal; "(", expression, ")"; composite_literal ;
            return {nullptr, false, 0};
        }
    }
}
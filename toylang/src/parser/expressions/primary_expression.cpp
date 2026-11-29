#include <parser/expressions/expressions.hpp>

namespace toylang::parsing {
    namespace parsers::expressions {
        ParsingResult ExpressionParser::parsePrimaryExpressions() {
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
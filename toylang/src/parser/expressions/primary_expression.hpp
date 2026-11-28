#pragma once
#include <parser/expressions/common.hpp>
#include <parser/parser.hpp>

namespace toylang::parsing {
    namespace ast::expressions {
        class PrimaryExpression : public ExpressionNode {};
    }
    namespace parsers::expressions {
        class PrimaryExpressionParser : public IParser {
        public:
            virtual std::string_view getName() override { return "expressions::PrimaryExpressionParser"; }
            ParsingResult parse() override;
        };
    }

};
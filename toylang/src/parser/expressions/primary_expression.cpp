#include "primary_expression.hpp"

namespace toylang::parsing {
    ParserRegistry<parsers::expressions::PrimaryExpressionParser> primary_expression_parser_registry;

    namespace parsers::expressions {
        ParsingResult PrimaryExpressionParser::parse() {
            return {};
        }
    }
}
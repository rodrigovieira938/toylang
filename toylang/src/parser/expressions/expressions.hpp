#include <parser/parser.hpp>
#include <lexer/lexer.hpp>
#include <parser/ast.hpp>
namespace toylang::parsing {
    namespace ast {
        class ExpressionNode : public Node {};
        namespace expressions {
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
    }
    namespace parsers::expressions {
        class ExpressionParser : public IParser {
        public:
            virtual std::string_view getName() override { return "expressions::PrimaryExpressionParser"; }
            ParsingResult parse() override {return parsePrimaryExpressions();}
            ParsingResult parseExpression() {return parse();}
            ParsingResult parseUnaryExpr();
            ParsingResult parsePostfixExpr();
            ParsingResult parsePrimaryExpressions();
            ParsingResult parseSelector();
            ParsingResult parseIndex();
            ParsingResult parseSlice();
            ParsingResult parseExpressionList();
            ParsingResult parseCompositeLIteral();
            ParsingResult parseFieldValue();
        };
        inline static ParserRegistry<parsers::expressions::ExpressionParser> _expressionsParser;
    }
}
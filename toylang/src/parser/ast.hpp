#pragma once

#include <iostream>
#include <memory>
#include <ostream>
#include <vector>
namespace toylang::parsing::ast {
    class Node {
    public:
        virtual ~Node() = default;
        virtual void print(int indent = 0) const { 
            printTo(std::cout, indent);
        }
        virtual void printTo(std::ostream& os, int indent = 0) const = 0;
    };
    class Program : public Node{
    public:
        //TODO: replace Node with statements
        std::vector<std::shared_ptr<Node>> nodes;

        void printTo(std::ostream& os, int indent = 0) const {
            for(int i = 0; i < indent; i++) {
                os << "\t";
            }
            os << "ast::Program:\n";
            for(auto& node : nodes) {
                node->printTo(os, indent+1);
            }
        }
    };
}
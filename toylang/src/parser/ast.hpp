#pragma once

#include <iostream>
#include <ostream>
namespace toylang::parsing::ast {
    class Node {
    public:
        virtual ~Node() = default;
        virtual void print(int indent = 0) const { 
            printTo(std::cout, indent);
        }
        virtual void printTo(std::ostream& os, int indent = 0) const = 0;
    };
}
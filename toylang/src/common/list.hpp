#pragma once

#include <vector>
namespace toylang::utils {
    template<typename T>
    bool isAny(const T& value, std::vector<T> vec) {
        for(auto& v : vec) {
            if(v==value) {
                return true;
            }
        }
        return false;
    }
}
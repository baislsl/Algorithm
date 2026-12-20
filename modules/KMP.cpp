//
// Created by baislsl on 17-8-31.
//

#include "KMP.hpp"
#include <bits/stdc++.h>

int main() {
    std::string obj = "abcab";
    std::string src = "asdabcabcababqwe";

    for (auto a: KMP::find(obj, src)) {
        std::cout << a << std::endl;
        std::cout << src.substr(a, obj.size()) << std::endl;
    }
}

//
// Created by baislsl on 2025/8/7.
//

#include "common.hpp"

class Solution {
public:
    int firstMissingPositive(vector<int> &ns) {
        int n = ns.size();
        for (int i = 0; i < ns.size(); i++) {
            if (ns[i] <= 0 || ns[i] > n) continue;
            while (ns[i] >= 1 && ns[i] <= n && ns[i] != i + 1 && ns[i] != ns[ns[i] - 1]) {
                swap(ns[i], ns[ns[i] - 1]);
            }
        }
        for (int i = 0; i < ns.size(); i++) {
            if (ns[i] != i + 1) return i + 1;
        }
        return n + 1;
    }

    int firstMissingPositiveInteger(vector<int> n) {
        return firstMissingPositive(n);
    }
};

int main() {
    Solution s;

    _print(s.firstMissingPositiveInteger(vector<int>{1}));
    _print(s.firstMissingPositiveInteger(vector<int>{1, 2, 0}));
    _print(s.firstMissingPositiveInteger(vector<int>{1, 9, 4, 3, 5, 2, 8}));
    _print(s.firstMissingPositiveInteger(vector<int>{3, 4, -1, 1}));
    _print(s.firstMissingPositiveInteger(vector<int>{7, 8, 9, 11, 12}));
}

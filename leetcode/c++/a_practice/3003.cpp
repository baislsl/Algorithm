//
// Created by baislsl on 2025/8/26.
//

#include "common.hpp"

class Solution {
public:
    int maxPartitionsAfterOperations(const string &s, int k) {
        int n = s.size();
        vector<vector<map<int,int>>> ca(n + 1, vector<map<int,int>>(2, map<int,int>()));
        auto mypopcount = [](int a) {
            return std::popcount(static_cast<unsigned long>(a));
        };
        auto solve = [&](auto &self, int i, bool changed, int mask) {
            if (i == n) return 0;
            if (ca[i][changed].count(mask)) return ca[i][changed][mask];
            int ans = 0;
            int nmask = mask | (1 << (s[i] - 'a'));
            if (mypopcount(nmask) > k) {
                ans = 1 + self(self, i + 1, changed, (1 << (s[i] - 'a')));
            } else {
                ans = self(self, i + 1, changed, nmask);
            }
            if (!changed) {
                for (char cc = 'a'; cc <= 'z'; ++cc) {
                    int nmask = mask | (1 << (cc - 'a'));
                    if (mypopcount(nmask) > k) {
                        ans = max(ans, 1 + self(self, i + 1, true, (1 << (cc - 'a'))));
                    } else {
                        ans = max(ans, self(self, i + 1, true, nmask));
                    }
                }

            }
            ca[i][changed][mask] = ans;
            return ans;
        };
        map<char,int> ss;
        return solve(solve, 0, false, 0) + 1;
    }
};

int main() {
    Solution s;
    _print(s.maxPartitionsAfterOperations("accca", 2));
    _print(s.maxPartitionsAfterOperations("abb", 1));
    _print(s.maxPartitionsAfterOperations("xxyz", 1));
    _print(s.maxPartitionsAfterOperations("aabaab", 3));
}

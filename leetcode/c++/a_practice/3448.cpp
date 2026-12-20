//
// Created by baislsl on 2025/8/28.
//
#include "common.hpp"

class Solution {
public:
    using ll = long long;
    long long countSubstrings(string s) {
        vector<vector<int> > md(10, vector<int>(10, 0));
        ll ans = 0;
        for (auto cc: s) {
            int v = cc - '0';
            vector<vector<int> > nmd(10, vector<int>(10, 0));
            for (int i = 1; i <= 9; i++) {
                nmd[i][v % i]++;
                for (int k = 0; k < i; k++) {
                    int cnt = md[i][k];
                    int nk = (k * 10 + v) % i;
                    nmd[i][nk] += cnt;
                }
            }
            ans += nmd[v][0];
            swap(md, nmd);
        }
        return ans;
    }
};

int main() {
    Solution s;
    _print(s.countSubstrings("12936"));
    _print(s.countSubstrings("5701283"));
    _print(s.countSubstrings("1010101010"));
    _print(s.countSubstrings(""));
}

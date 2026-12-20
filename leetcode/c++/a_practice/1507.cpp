//
// Created by baislsl on 2025/8/21.
//
#include "common.hpp"

class Solution {
public:
    string minInteger(const string &s, int k) {
        int n = s.size();
        set<pair<int, int> > st;
        vector<int> gt(n);
        vector<int> ct(10, 0);
        for (int i = 0; i < n; i++) {
            st.emplace(s[i] - '0', i);
            for (int j = 9; j > s[i] - '0'; j--) {
                gt[i] += ct[j];
            }
            ct[s[i] - '0']++;
        }
        vector<bool> mov(n, false);
        auto it = st.begin();
        int mIdx = n;
        while (it != st.end() && k > 0) {
            auto [v, i] = *it;
            if (k >= gt[i] && gt[i] != 0 && i < mIdx) {
                k -= gt[i];
                mov[i] = true;
            } else if (k < gt[i]) {
                mIdx = min(mIdx, i);
            }
            ++it;
        }

        vector<int> ans(n, -1);
        vector<int> lt(10, 0);
        for (int i = n - 1; i >= 0; i--) {
            int idx = i;
            int v = s[i] - '0';
            for (int j = 0; j < v; j++) {
                idx += lt[j];
            }
            if (mov[i]) {
                idx -= gt[i];
            }
            assert(ans[idx] == -1);
            ans[idx] = v;
            if (mov[i]) lt[v]++;
        }
        if (k > 0) {
            int i = 0;
            while (i + 1 < n && ans[i] <= ans[i + 1]) i++;
            if (i + 1 < n) {
                assert(i + 1 - k >= 0);
                for (int j = i + 1; j > i + 1 - k; j--) swap(ans[j], ans[j - 1]);
            }
        }
        string rst = "";
        for (auto i: ans) rst += to_string(i);
        return rst;
    }
};

int main() {
    Solution s;
    _print(s.minInteger("66734735310005051622492887188185749505275129252273007816637627033869776847476632559216710454753", 63));
    _print(s.minInteger("5545649780", 10));
    _print(s.minInteger("4244434441", 2));
    _print(s.minInteger("444434441", 2));
    _print(s.minInteger("123444434441", 2));
    _print(s.minInteger("294984148179", 11));
    _print(s.minInteger("4321", 4));
    _print(s.minInteger("100", 1));
    _print(s.minInteger("36789", 1000));
}

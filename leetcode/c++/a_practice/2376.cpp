//
// Created by baislsl on 2025/8/5.
//

#include "common.hpp"
/*
23456

00000, 20000
20000, 23000
23000, 23400
23400, 23450
[23450, 23456)

*/
class Solution {
public:
    using ll = long long;

    int countSpecialNumbers(int n) {
        vector<int> ns;
        while (n) {
            ns.push_back(n % 10);
            n /= 10;
        }
        ll ans = 0;
        for (int i = 0; i < ns.size(); ++i) {
            set<int> prefix;
            for (int j = i + 1; j < ns.size(); ++j) prefix.insert(ns[j]);

            if (prefix.size() != ns.size() - i - 1) continue;
            for (int j = 0; j < ns[i]; j++) {
                if (prefix.count(j)) continue;

                if (i == ns.size() - 1 && j == 0) {
                    for (int k = 1; k < ns.size(); k++) {
                        ll rst = 1;
                        int rep = k, cadi = 9;
                        while (rep--) {
                            rst *= cadi--;
                            if (rep == k - 1) cadi++;
                        }
                        ans += rst;
                    }
                } else {
                    int cadi = 10 - prefix.size() - 1;
                    ll rst = 1, rep = i;
                    while (rep--) rst *= cadi--;
                    ans += rst;
                }
            }
            auto _ = ans;
        }
        set<int> ss(ns.begin(), ns.end());
        if (ss.size() == ns.size()) ans += 1;
        return ans;
    }
};

int main() {
    Solution s;
    _print(s.countSpecialNumbers(135));
    _print(s.countSpecialNumbers(20));
    _print(s.countSpecialNumbers(5));
}

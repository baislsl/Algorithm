//
// Created by baislsl on 2025/8/20.
//
#include "common.hpp"

class Solution {
public:
    using ll = long long;

    long long maximumSum(const vector<int> &nums) {
        int n = nums.size();
        ll ans = 0;
        for (int i = 1; i * i <= n; i++) {
            ans += nums[i * i - 1];
        }
        for (auto i: nums) ans = max<ll>(ans, i);

        for (int i = 1; i <= n; i++) {
            ll rst = 0;
            for (int j = 1; i * j * j <= n; j++) {
                rst += nums[i * j * j - 1];
            }
            ans = max<ll>(ans, rst);
        }
        return ans;
    }
};

int main() {
    Solution s;
    _print(s.maximumSum({8, 7, 3, 5, 7, 2, 4, 9}));
    _print(s.maximumSum({8, 10, 3, 8, 1, 13, 7, 9, 4}));
    _print(s.maximumSum({23,27,42,3,33,36,43,32,27,48,40,22,5,36,48}));
}

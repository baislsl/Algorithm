#include "common.hpp"

using namespace std;

class Solution {
public:
    using ll = long long;

    long long maxProduct(const vector<int> &nums) {
        auto ns = nums;
        int mask = 0;
        for (auto i : ns) {
            mask |= i;
        }
        vector<ll> dp(mask + 1, 0);
        for (auto i : ns) dp[i] = i;
        for (int i = 1; i <= mask; i++) {
            for (int j = 0; (1 << j) <= i; j++) {
                if (i&(1 << j)) {
                    dp[i] = max(dp[i], dp[i - (1 << j)]);
                }
            }
        }

        ll ans = 0;
        for (auto i : ns) {
            ll ri = mask - i;
            ans = max(ans, i * dp[ri]);
        }
        return ans;
    }
};

int main() {
    Solution s;
    _print(s.maxProduct({1, 2, 3, 4, 5, 6, 7}));

    _print(s.maxProduct({64, 8, 32}));

    _print(s.maxProduct({5, 6, 4}));
    _print(s.maxProduct({}));
}

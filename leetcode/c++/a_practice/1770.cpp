//
// Created by baislsl on 2025/8/5.
//
#include "common.hpp"

using namespace std;

class Solution {
public:
    using ll = long long;

    int maximumScore(const vector<int> &ns, const vector<int> &mul) {
        int n = ns.size(), m = mul.size();
        vector<vector<ll> > dp(m + 1, vector<ll>(m + 1, std::numeric_limits<ll>::min()));
        dp[0][0] = 0;
        ll ans = std::numeric_limits<ll>::min();
        for (int i = 0; i <= m; i++) {
            for (int j = 0; j + i <= m; j++) {
                if (i != 0) {
                    dp[i][j] = max(dp[i][j], dp[i - 1][j] + mul[i + j - 1] * ns[i - 1]);
                }
                if (j != 0) {
                    dp[i][j] = max(dp[i][j], dp[i][j - 1] + mul[i + j - 1] * ns[n - j]);
                }
                if (i + j == m) ans = max(ans, dp[i][j]);
            }
        }
        return ans;
    }


int main() {
    Solution s;
    _print(s.maximumScore({-1000, -1000}, {1000, 1000}));
    _print(s.maximumScore({1, 2, 3}, {3, 2, 1}));
    _print(s.maximumScore({-5, -3, -3, -2, 7, 1}, {-10, -5, 3, 4, 6}));
}

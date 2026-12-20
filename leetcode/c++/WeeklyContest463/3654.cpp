#include "common.hpp"

using namespace std;

class Solution {
    using ll = long long;

public:
    long long minArraySum(const vector<int> &ns, int k) {
        int n = ns.size();
        vector<ll> prefix(n + 1, 0);
        for (int i = 1; i <= n; i++) prefix[i] = prefix[i - 1] + ns[i - 1];

        vector<ll> dp(n + 1, 0);
        vector<ll> leave(k + 1, std::numeric_limits<ll>::max());
        leave[0] = 0;
        for (int i = 1; i <= n; i++) {
            dp[i] = dp[i - 1];
            int md = prefix[i] % k;
            if (leave[md] != std::numeric_limits<ll>::max()) {
                dp[i] = max(dp[i], prefix[i] - leave[md]);
            }
            leave[md] = min(leave[md], prefix[i] - dp[i]);
        }
        ll ans = 0;
        for (int i = 0; i < n; i++) ans += ns[i];
        return ans - dp[n];
    }
};

int main() {
    Solution s;
    _print(s.minArraySum({1, 1, 1}, 2));
    _print(s.minArraySum({3, 1, 4, 1, 5}, 3));
    _print(s.minArraySum({7, 1, 10, 1, 7}, 4));
    _print(s.minArraySum({1, 10, 1, 7}, 4));
}

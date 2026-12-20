#include "common.hpp"

using namespace std;

class Solution {
    using ll = long long;

public:
    long long maxProfit(const vector<int> &prices, const vector<int> &strategy, int k) {
        ll ans = 0;
        int n = prices.size();
        for (int i = 0; i < n; i++) {
            ans += prices[i] * strategy[i];
        }

        ll rst = 0;
        for (int i = k / 2; i < k; i++) {
            rst += prices[i];
        }
        for (int i = k; i < n; i++) {
            rst += prices[i] * strategy[i];
        }
        ans = max(ans, rst);
        // i.. i+k/2-1; i+k/2,,, i+k-1
        for (int i = 1; i + k - 1 < n; i++) {
            rst += prices[i - 1] * strategy[i - 1];
            rst -= prices[i - 1 + k / 2];
            rst -= prices[i + k - 1] * strategy[i + k - 1];
            rst += prices[i + k - 1];
            ans = max(ans, rst);
        }
        return ans;
    }
};

int main() {
    Solution s;
    _print(s.maxProfit({1, 2, 3, 4, 5}, {-1, 0, 1, 0,1}, 4));

    _print(s.maxProfit({4, 2, 8}, {-1, 0, 1}, 2));
    _print(s.maxProfit({5, 4, 3}, {1, 1, 0}, 2));
}

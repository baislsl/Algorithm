#include "common.hpp"

using namespace std;

class Solution {
public:
    using ll = long long;

    void solve(const vector<int> &positions, const vector<int> &revenue, int gap, vector<ll> &rst) {
        int n = positions.size();
        rst[0] = 0;
        for (int i = 0; i < n; i++) {
            rst[i + 1] = rst[i];
            auto it = upper_bound(positions.begin(), positions.end(), positions[i] - gap);
            int offset = std::distance(positions.begin(), it);
            rst[i + 1] = max(rst[i + 1], rst[offset] + revenue[i]);
        }
    }

    long long maxRevenue(const vector<int> &positions, const vector<int> &revenue, int gap, ll boost) {
        int n = positions.size();
        vector<ll> dp1(n + 1), dp2(n + 1);
        solve(positions, revenue, gap, dp1);
        vector<int> rpos(positions.rbegin(), positions.rend());
        for (auto &i: rpos) i = -i;
        vector<int> rrev(revenue.rbegin(), revenue.rend());
        solve(rpos, rrev, gap, dp2);

        ll rst = dp1[n];
        // _print("--start--");
        // _print("dp1", dp1);
        // _print("dp2", dp2);

        for (int i = 0; i < n; i++) {
            auto it1 = upper_bound(positions.begin(), positions.end(), positions[i] - 2 * gap);
            auto it2 = upper_bound(rpos.begin(), rpos.end(), rpos[n - i - 1] - 2 * gap);
            int offset1 = std::distance(positions.begin(), it1);
            int offset2 = std::distance(rpos.begin(), it2);
            ll v = revenue[i] * boost + dp1[offset1] + dp2[offset2];
            //_print("i", i, v, offset1, offset2, dp1[offset1], dp2[offset2]);
            rst = max(rst, v);
        }
        return rst;
    }
};

int main() {
    Solution s;
    _print(s.maxRevenue({1, 5, 9}, {2, 3, 4}, 4, 2)); // 10
    _print(s.maxRevenue({1, 3, 5}, {2, 6, 3}, 2, 2)); // 12
    _print(s.maxRevenue({1, 3, 5}, {2, 3, 2}, 2, 2)); // 7
}

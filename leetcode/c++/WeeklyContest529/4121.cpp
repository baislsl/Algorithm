#include "common.hpp"

using namespace std;

class Solution {
public:
    using ll = long long;

    long long minCost(const vector<int> &nums) {
        int n = nums.size();
        bool fg = false;
        for (auto v: nums) {
            if (v != nums[0]) {
                fg = true;
                break;
            }
        }
        if (!fg) return 0;

        int cur = 0;
        ll ans = LLONG_MAX;
        while (cur < n) {
            int ed = cur;
            while (ed + 1 < n && nums[ed + 1] == nums[cur]) ed++;

            ll changed = n - (ed - cur + 1);
            if (ed == cur && (ed == n - 1 || cur == 0)) {
            } else {
                ans = min(ans, changed * nums[cur]);
            }
            cur = ed + 1;
        }
        return ans;
    }
};

int main() {
    Solution s;
    _print(s.minCost({3, 3, 3, 6, 3, 3})); // 9

    _print(s.minCost({1, 2, 3})); // 4
    _print(s.minCost({3, 2, 1})); // 4
    _print(s.minCost({3, 4, 4, 5, 4, 4, 3})); // 20
    _print(s.minCost({2, 2, 2})); // 0
}

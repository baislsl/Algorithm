#include "common.hpp"

using namespace std;

class Solution {
public:
    using ll = long long;

    long long minCost(const vector<int> &nums) {
        ll ans = nums[0] + nums[nums.size() - 1];
        vector<int> ns;
        for (int i = 1; i < nums.size() - 1; i++) {
            ns.push_back(nums[i]);
        }
        sort(ns.begin(), ns.end());
        for (int i = 0; i + 1 < ns.size(); i += 2) {
            int add = ns[i] + ns[i + 1];
            if (add < 0) {
                ans += add;
            } else {
                break;
            }
        }
        return ans;
    }
};

int main() {
    Solution s;
    _print(s.minCost({2, -7, 3, -5})); // -7
    _print(s.minCost({4, 0, -5, 2})); // 1
    _print(s.minCost({7, -8, 1})); // 8
}

#include "common.hpp"

using namespace std;

class Solution {
public:
    long long maxTotalValue(const vector<int> &nums, int k) {
        long long mi = nums[0], mx = nums[0];
        for (auto v : nums) {
            mi = min<long long>(mi, v);
            mx = max<long long>(mx, v);
        }
        return (mx - mi)*k;
    }
};

int main() {
    Solution s;
    _print(s.maxTotalValue({1, 3, 2}, 2));
    _print(s.maxTotalValue({4, 2, 5, 1}, 3));
    _print(s.maxTotalValue({4, 2, 5, 1, 6}, 3));
}

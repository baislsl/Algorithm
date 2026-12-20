#include "common.hpp"

using namespace std;

class Solution {
public:
    int longestSubsequence(const vector<int>& nums) {
        int xr = 0;
        for (auto v : nums) {
            xr ^= v;
        }
        if (xr != 0) return nums.size();
        for (auto v : nums) {
            if ((xr ^ v) != 0) return nums.size() - 1;
        }
        return 0;
    }
};

int main() {
    Solution s;
    _print(s.longestSubsequence({1,2,3}));
    _print(s.longestSubsequence({2,3,4}));
    _print(s.longestSubsequence({0, 0, 1}));
    _print(s.longestSubsequence({0, 0, 1, 1}));
    _print(s.longestSubsequence({0, 0, 0}));
}

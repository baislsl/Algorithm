#include "common.hpp"

using namespace std;

class Solution {
public:
    int longestSubarray(const vector<int>& nums) {
        int ans = 2;
        int rst = 2;
        for (int i = 2; i < nums.size(); i++) {
            if (nums[i] == nums[i - 1] + nums[i - 2]) {
                rst++;
            } else {
                rst = 2;
            }
            ans = max(ans, rst);
        }
        return ans;
    }
};
int main() {
    Solution s;
    _print(s.longestSubarray({1,1,1,1,2,3,5,1}));
    _print(s.longestSubarray({5,2,7,9,16}));
    _print(s.longestSubarray({1000000000,1000000000,1000000000}));
}

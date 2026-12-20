#include "common.hpp"

using namespace std;

class Solution {
public:
    int maxBalancedSubarray(const vector<int> &nums) {
        map<int, map<int, int> > m;
        int sm = 0, eos = 0;
        int ans = 0;
        m[0][0] = -1;
        for (int i = 0; i < nums.size(); i++) {
            sm ^= nums[i];
            if (nums[i] % 2 == 0) {
                eos++;
            } else {
                eos--;
            }
            if (!m[sm].contains(eos)) {
                m[sm][eos] = i;
            } else {
                ans = max(ans, i - m[sm][eos]);
            }
        }
        return ans;
    }
};

int main() {
    Solution s;
    _print(s.maxBalancedSubarray({3, 1, 3, 2, 0}));
    _print(s.maxBalancedSubarray({3, 2, 8, 5, 4, 14, 9, 15}));
    _print(s.maxBalancedSubarray({0}));
}

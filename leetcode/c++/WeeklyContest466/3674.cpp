#include "common.hpp"

using namespace std;

class Solution {
public:
    int minOperations(const vector<int>& nums) {
        int v = nums[0];
        for (auto i : nums) {
            if (i != v) return 1;
        }
        return 0;
    }
};

int main() {
    Solution s;
    _print(s.minOperations({1,2}));
    _print(s.minOperations({5,5,5}));
    _print(s.minOperations({3}));
}

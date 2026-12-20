#include "common.hpp"

using namespace std;

class Solution {
public:
    int alternatingSum(vector<int>& nums) {
        int v = 1, ans = 0;
        for(auto i : nums) {
            ans += v*i;
            v = -v;
        }
        return ans;
    }
};

int main() {
    Solution s;
    _print("470");
}

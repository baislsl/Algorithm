#include "common.hpp"

using namespace std;

class Solution {
public:
    int evenNumberBitwiseORs(const vector<int>& nums) {
        int ans = 0;
        for (auto v : nums) {
            if (v%2 == 0) ans |= v;
        }
        return ans;
    }
};

int main() {
    Solution s;
    _print(s.evenNumberBitwiseORs({1,2,3,4,5,6,7}));
    _print(s.evenNumberBitwiseORs({7,9,11}));
    _print(s.evenNumberBitwiseORs({1,8,16}));

}

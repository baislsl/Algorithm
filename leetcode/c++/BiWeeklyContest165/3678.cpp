#include "common.hpp"

using namespace std;

class Solution {
public:
    int smallestAbsent(const vector<int>& nums) {
        set<int> s(nums.begin(), nums.end());

        double sm = 0;
        for (auto i : nums) sm += i;
        sm /= nums.size();
        int rst = sm;
        if (rst <= sm) rst += 1;
        rst = max(rst, 1);
        while (s.find(rst) != s.end()) rst += 1;
        return rst;
    }
};

int main() {
    Solution s;
    _print(s.smallestAbsent({3,5}));
    _print(s.smallestAbsent({-1, 1,2}));
    _print(s.smallestAbsent({4,-1}));
    _print(s.smallestAbsent({-34}));
}

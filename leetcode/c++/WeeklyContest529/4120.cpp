#include "common.hpp"

using namespace std;

class Solution {
public:
    int countDominantElements(const vector<int> &nums) {
        if (nums.size() == 1) return 1;

        int ans = 0;
        for (int i = 0; i < nums.size(); ++i) {
            vector<int> ng;
            if (i > 0) ng.push_back(nums[i - 1]);
            if (i + 1 < nums.size()) ng.push_back(nums[i + 1]);
            int st = 0;
            for (auto v: ng) st += v;
            if (nums[i] >= static_cast<double>(st) / ng.size()) ans++;
        }
        return ans;
    }
};

int main() {
    Solution s;
    _print(s.countDominantElements({1, 10, 2}));
    _print(s.countDominantElements({6, 4, 2}));
    _print(s.countDominantElements({7}));
}

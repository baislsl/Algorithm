#include "common.hpp"

using namespace std;

class Solution {
public:
    vector<int> maxKDistinct(const vector<int>& nums, int k) {
        set<int> s(nums.begin(), nums.end());
        vector<int> ans;
        for (auto it = s.rbegin(); it != s.rend(); ++it) {
            ans.push_back(*it);
            if (ans.size() == k) break;
        }
        return ans;
    }
};

int main() {
    Solution s;
    _print(s.maxKDistinct({84,93,100,77,90}, 3));
    _print(s.maxKDistinct({84,93,100,77,93}, 3));
    _print(s.maxKDistinct({1,1,1,2,2,2}, 6));
}

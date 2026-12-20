#include "common.hpp"

using namespace std;

class Solution {
public:
    int earliestTime(const vector<vector<int>>& tasks) {
        int ans = INT_MAX;
        for (auto &t : tasks) {
            ans = min(ans, t[0] + t[1]);
        }
        return ans;
    }
};

int main() {
    Solution s;
    _print(s.earliestTime({{1,6},{2,3}}));
    _print(s.earliestTime({{100,100},{100,100},{100,100}}));
}

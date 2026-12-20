//
// Created by baislsl on 2025/8/12.
//
#include "common.hpp"

class Solution {
public:
    int maxIncreasingGroups(const vector<int> &_usageLimits) {
        auto usageLimits = _usageLimits;

        sort(usageLimits.rbegin(), usageLimits.rend());
        int n = usageLimits.size();

        auto solve = [&](int group) {
            auto lmt = usageLimits;
            int i = 0, j = i;
            while (i < n && group != 0) {
                if (j <= i) j = i + 1;
                while (lmt[i] < group && j < n) {
                    int gap = group - lmt[i];
                    int sto = min(gap, lmt[j]);
                    lmt[j] -= sto;
                    lmt[i] += sto;
                    while (j < n && lmt[j] == 0) j++;
                }
                if (lmt[i] < group) return false;
                group--;
                i++;
            }
            if (group == 0) return true;
            return false;
        };

        int lo = 1, ri = n;
        int ans = 1;
        solve(5);
        while (lo <= ri) {
            int mid = lo + (ri - lo) / 2;
            if (solve(mid)) {
                ans = mid;
                lo = mid + 1;
            } else {
                ri = mid - 1;
            }
        }
        return ans;
    }
};

int main() {
    Solution s;
    _print(s.maxIncreasingGroups({1, 1, 2, 10, 9, 2}));
    _print(s.maxIncreasingGroups({1, 7, 7, 1}));
    _print(s.maxIncreasingGroups({7, 10, 4, 5, 7, 4, 5, 3, 5, 6}));
    _print(s.maxIncreasingGroups({1, 2, 5}));
    _print(s.maxIncreasingGroups({2, 1, 2}));
    _print(s.maxIncreasingGroups({1, 1}));
}

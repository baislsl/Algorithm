//
// Created by baislsl on 2025/8/29.
//


#include "common.hpp"

class Solution {
public:
    int numberOfPairs(const vector<vector<int> > &_points) {
        auto points = _points;
        int n = points.size();
        sort(points.begin(), points.end(), [](auto &a, auto &b) {
            return a[0] == b[0] ? a[1] > b[1] : a[0] < b[0];
        });
        int ans = 0;
        for (int i = n - 1; i >= 0; i--) {
            int y = INT_MAX;
            for (int j = i - 1; j >= 0; j--) {
                if (points[i][1] <= points[j][1] && y > points[j][1]) {
                    y = points[j][1];
                    ans ++;
                }
            }
        };
        return ans;
    }
};



int main() {
    Solution s;
    _print(s.numberOfPairs({{0,1}, {6,1}}));
    _print(s.numberOfPairs({{1,1}, {2,2},{3,3}}));
    _print(s.numberOfPairs({{6,2}, {4,4},{2,6}}));
    _print(s.numberOfPairs({{1,3}, {3,1},{1,1}}));

}

//
// Created by baislsl on 2025/8/8.
//
#include "common.hpp"

class Solution {
public:
    int numBusesToDestination(const vector<vector<int> > &routes, int source, int target) {
        int n = routes.size();
        map<int, vector<int> > mp;
        for (int i = 0; i < n; i++) {
            for (auto r: routes[i]) {
                mp[r].push_back(i);
            }
        }

        bitset<510> visited1;
        bitset<1000010> visited2;
        visited2[source] = true;
        queue<pair<int, int> > q;
        q.push(make_pair(source, 0));
        while (!q.empty()) {
            auto [cur, step] = q.front();
            if (cur == target) return step;
            q.pop();
            step++;
            for (auto i: mp[cur]) {
                if (!visited1[i]) {
                    visited1[i] = true;
                    for (auto next: routes[i]) {
                        if (!visited2[next]) {
                            visited2[next] = true;
                            q.push(make_pair(next, step));
                        }
                    }
                }
            }
        }
        return -1;
    }
};

#include <numbers>
int main() {
    Solution s;
    _print(s.numBusesToDestination({{1, 2, 7}, {3, 6, 7}}, 1, 6));
    _print(s.numBusesToDestination({{7, 12}, {4, 5, 15}, {6}, {15, 19}, {9, 12, 13}}, 15, 12));
}

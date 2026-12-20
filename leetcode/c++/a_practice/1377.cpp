//
// Created by baislsl on 2025/8/15.
//

#include "common.hpp"


class Solution {
public:
    double frogPosition(int n, const vector<vector<int> > &edges, int t, int target) {
        vector<vector<double> > adj(n + 1, vector<double>());
        for (auto &e: edges) {
            int a = e[0], b = e[1];
            adj[a].push_back(b);
            adj[b].push_back(a);
        }
        double ans = 0;

        auto trac = [&](auto &self, int cur, int prev, double val, int step) {
            int child = adj[cur].size();
            if (prev != -1) child -= 1;
            if (cur == target) {
                if (step == t || (step < t && child == 0)) {
                    ans = 1.0 / val;
                }
                return;
            }
            for (auto cd: adj[cur]) {
                if (cd == prev) continue;
                self(self, cd, cur, val * child, step + 1);
            }
        };

        trac(trac, 1, -1, 1.0, 0);
        return ans;
    }
};

int main() {
    Solution s;
    _print(s.frogPosition(7, {{1, 2}, {1, 3}, {1, 7}, {2, 4}, {2, 6}, {3, 5}}, 2, 4));
}

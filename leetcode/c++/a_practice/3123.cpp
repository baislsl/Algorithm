//
// Created by baislsl on 2025/8/4.
//

#include "common.hpp"

using namespace std;

class Solution {
public:
    vector<bool> findAnswer(int n, const vector<vector<int> > &edges) {
        int m = edges.size();
        vector<vector<pair<int, int> > > adj(n);
        for (int i = 0; i < m; i++) {
            auto &e = edges[i];
            int a = e[0], b = e[1], w = e[2];
            adj[a].emplace_back(b, i);
            adj[b].emplace_back(a, i);
        }
        vector<long> dp(n, -1);
        set<pair<int, int> > ss;
        dp[0] = 0;
        ss.insert({0, 0});
        while (!ss.empty()) {
            auto [wi, cur] = *ss.begin();
            ss.erase(ss.begin());
            for (auto [next, idx]: adj[cur]) {
                int w = edges[idx][2];
                if (dp[next] == -1 || dp[next] > dp[cur] + w) {
                    ss.erase({dp[next], next});
                    dp[next] = dp[cur] + w;
                    ss.insert({dp[next], next});
                }
            }
        }
        vector<bool> ans(m, false);
        if (dp[n - 1] == -1) return ans;
        set<int> s;
        s.insert(n - 1);
        while (!s.empty()) {
            int cur = *s.begin();
            s.erase(s.begin());
            for (auto [next, idx]: adj[cur]) {
                int w = edges[idx][2];
                if (dp[next] + w == dp[cur]) {
                    ans[idx] = true;
                    s.insert(next);
                }
            }
        }
        return ans;
    }
};

void print(const vector<bool> &v) {
    cout << "{";
    for (auto i: v) cout << (i ? "true" : "false") << " ";
    cout << "}" << endl;
}

int main() {
    Solution s;
    print(s.findAnswer(6, {{0, 1, 4}, {0, 2, 1}, {1, 3, 2}, {1, 4, 3}, {1, 5, 1}, {2, 3, 1}, {3, 5, 3}, {4, 5, 2}}));
    print(s.findAnswer(4, {{2, 0, 1}, {0, 1, 1}, {0, 3, 4}, {3, 2, 2}}));
}

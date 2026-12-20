#include "common.hpp"

using namespace std;

class Solution {
public:
    int maxPartitionFactor(const vector<vector<int> > &pt) {
        int n = pt.size();

        auto dis = [&](int i, int j) {
            return abs(pt[i][0] - pt[j][0]) + abs(pt[i][1] - pt[j][1]);
        };

        auto solve = [&](int tg) -> bool {
            vector<vector<int> > adj(n);
            for (int i = 0; i < n; i++) {
                for (int j = i + 1; j < n; j++) {
                    if (dis(i, j) < tg) {
                        adj[i].push_back(j);
                        adj[j].push_back(i);
                    }
                }
            }

            vector<int> color(n, 0);
            for (int i = 0; i < n; i++) {
                if (color[i] != 0) continue;
                queue<int> q;
                color[i] = 1;
                q.push(i);
                while (!q.empty()) {
                    int u = q.front();
                    q.pop();
                    for (auto v: adj[u]) {
                        if (color[v] == 0) {
                            color[v] = -color[u];
                            q.push(v);
                        } else if (color[v] == color[u]) {
                            return false;
                        }
                    }
                }
            }
            return true;
        };

        int mxi = 0;
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                mxi = max(mxi, dis(i, j));
            }
        }
        if (n <= 2) return 0;

        int li = 0, ri = mxi;
        int ans = 0;
        while (li <= ri) {
            int mid = li + (ri - li) / 2;
            if (solve(mid)) {
                ans = mid;
                li = mid + 1;
            } else {
                ri = mid - 1;
            }
        }
        return ans;
    }

};

int main() {
    Solution s;
    _print(s.maxPartitionFactor({{0, 0}, {0, 2}, {2, 0}, {2, 2}}));
    _print(s.maxPartitionFactor({{0, 0}, {0, 1}, {10, 0}}));
}

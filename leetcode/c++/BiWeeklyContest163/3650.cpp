#include "common.hpp"

using namespace std;

class Solution {
public:
    int minCost(int n, const vector<vector<int> > &edges) {
        vector<vector<pair<int, int> > > adj(n, vector<pair<int, int> >());
        for (auto &e: edges) {
            int u = e[0], v = e[1], w = e[2];
            adj[u].push_back({v, w});
            adj[v].push_back({u, w * 2});
        }

        set<pair<int, int> > st;
        vector<int> dis(n, INT_MAX);
        dis[0] = 0;
        st.insert({dis[0], 0});
        while (!st.empty()) {
            auto [cost, cur] = *st.begin();
            st.erase(st.begin());
            if (cost > dis[cur]) continue;
            dis[cur] = cost;

            for (auto &[next, w]: adj[cur]) {
                int nw = cost + w;
                if (nw < dis[next]) {
                    dis[next] = nw;
                    st.insert({dis[next], next});
                }
            }
        }
        if (dis[n - 1] == INT_MAX) return -1;
        return dis[n - 1];
    }
};

int main() {
    Solution s;
    _print(s.minCost(4, {{0, 1, 3}, {3, 1, 1}, {2, 3, 4}, {0, 2, 2}}));
    _print(s.minCost(4, {{0, 2, 1}, {2, 1, 1}, {1, 3, 1}, {2, 3, 3}}));
}

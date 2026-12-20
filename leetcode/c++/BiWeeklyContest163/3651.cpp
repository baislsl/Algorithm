#include "common.hpp"

using namespace std;


template<class T>
bool cmin(T &a, const T &b) {
    bool B = a > b;
    a = min(a, b);
    return B;
}

template<class T>
bool cmax(T &a, const T &b) {
    bool B = a < b;
    a = max(a, b);
    return B;
}

class Solution {
public:
    int minCost(const vector<vector<int> > &grid, int k) {
        int m = grid.size(), n = grid[0].size();
        vector<vector<vector<int> > > dp(k + 1, vector<vector<int> >(m, vector<int>(n, INT_MAX)));
        map<int, vector<pair<int, int> > > mp;
        vector<pair<int, int> > st;
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                mp[grid[i][j]].emplace_back(i, j);
            }
        }

        for (int kk = 0; kk <= k; kk++) {
            dp[kk][0][0] = 0;
            if (kk > 0) {
                int minCost = INT_MAX;
                for (auto iter = mp.rbegin(); iter != mp.rend(); ++iter) {
                    for (auto [i, j]: iter->second) {
                        cmin(minCost, dp[kk - 1][i][j]);
                    }
                    for (auto [i, j]: iter->second) {
                        cmin(dp[kk][i][j], minCost);
                    }
                }
            }

            for (int i = 0; i < m; i++) {
                for (int j = 0; j < n; j++) {
                    if (i > 0) {
                        cmin(dp[kk][i][j], dp[kk][i - 1][j] + grid[i][j]);
                    }
                    if (j > 0) {
                        cmin(dp[kk][i][j], dp[kk][i][j - 1] + grid[i][j]);
                    }
                }
            }
        }
        //_print(dp);
        return dp[k][m - 1][n - 1];
    }
};

int main() {
    Solution s;
    _print(s.minCost({{9, 2, 7, 9, 17, 11, 6, 23, 24}, {17, 10, 19, 8, 19, 18, 27, 16, 23}}, 2));
    _print(s.minCost({{1, 3, 3}, {2, 5, 4}, {4, 3, 5}}, 2));
    _print(s.minCost({{1, 2}, {2, 3}, {3, 4}}, 1));
}

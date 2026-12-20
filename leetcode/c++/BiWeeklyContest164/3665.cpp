#include "common.hpp"

using namespace std;

class Solution {
public:
    int uniquePaths(const vector<vector<int> > &grid) {
        const int MOD = 1e9+7;
        int n = grid.size(), m = grid[0].size();
        vector<vector<long> > dpr(n, vector<long>(m, 0)), dpd(n, vector<long>(m, 0));
        dpr[0][0] = 1;
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                if (i > 0) {
                    if (grid[i - 1][j] == 0) {
                        dpr[i][j] = dpr[i - 1][j] + dpd[i - 1][j];
                    } else {
                        dpr[i][j] = dpd[i - 1][j];
                    }
                }

                if (j > 0) {
                    if (grid[i][j - 1] == 0) {
                        dpd[i][j] = dpr[i][j - 1] + dpd[i][j - 1];
                    } else {
                        dpd[i][j] = dpr[i][j - 1];
                    }
                }
                dpr[i][j] %= MOD;
                dpd[i][j] %= MOD;
            }
        }
        long ans = dpr[n - 1][m - 1] + dpd[n - 1][m - 1];
        return ans % MOD;
    }
};

int main() {
    Solution s;
    _print(s.uniquePaths({{0, 1, 0}, {0, 0, 1}, {1, 0, 0}}));
    _print(s.uniquePaths({{0, 0}, {0, 0}}));
    _print(s.uniquePaths({{0, 1, 1}, {1, 1, 0}}));
}

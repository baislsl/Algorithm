//
// Created by baislsl on 2025/8/7.
//
#include "common.hpp"


class Solution {
public:
    template<class T>
    bool ckmin(T &a, const T &b) {
        bool B = a > b;
        a = min(a, b);
        return B;
    }

    template<class T>
    bool ckmax(T &a, const T &b) {
        bool B = a < b;
        a = max(a, b);
        return B;
    }

    int maxCollectedFruits(const vector<vector<int> > &mat) {
        int n = mat.size();
        vector<vector<int> > dp1(n, vector<int>(n, 0));
        vector<vector<int> > dp2(n, vector<int>(n, 0));

        for (int i = 0; i < n; i++) {
            for (int j = n - 1; j + i >= n - 1 && i != j; j--) {
                if (i == 0 && j == n - 1) {
                    dp1[i][j] = mat[i][j];
                    continue;
                }
                int rst = dp1[i - 1][j];
                if (j - 1 >= 0) ckmax(rst, dp1[i - 1][j - 1]);
                if (j + 1 < n) ckmax(rst, dp1[i - 1][j + 1]);
                dp1[i][j] = rst + mat[i][j];
                if (i == j) dp1[i][j] = 0;
            }
        }
        for (int j = 0; j < n; j++) {
            for (int i = n - 1; i + j >= n - 1 && i != j; i--) {
                if (i == n - 1 && j == 0) {
                    dp2[i][j] = mat[i][j];
                    continue;
                }

                int rst = dp2[i][j - 1];
                if (i - 1 >= 0) ckmax(rst, dp2[i - 1][j - 1]);
                if (i + 1 < n) ckmax(rst, dp2[i + 1][j - 1]);
                dp2[i][j] = rst + mat[i][j];
                if (i == j) dp2[i][j] = 0;
            }
        }
        int ans = dp2[n - 1][n - 2] + dp1[n - 2][n - 1];
        for (int i = 0; i < n; i++) ans += mat[i][i];
        return ans;
    }
};

int main() {
    Solution s;
    _print(s.maxCollectedFruits({{1, 2, 3, 4}, {5, 6, 8, 7}, {9, 10, 11, 12}, {13, 14, 15, 16}}));
}

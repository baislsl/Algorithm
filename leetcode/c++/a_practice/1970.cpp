//
// Created by baislsl on 2025/8/5.
//
#include "common.hpp"

class Solution {
public:
    int latestDayToCross(int row, int col, const vector<vector<int> > &cells) {
        map<pair<int, int>, int> cmap;
        for (int i = 0; i < cells.size(); i++) {
            cmap[make_pair(cells[i][0] - 1, cells[i][1] - 1)] = i;
        }

        auto valid = [&](int day, int row, int col) {
            return cmap[make_pair(row, col)] >= day;
        };

        const vector<int> dirs{0, 1, 0, -1, 0};

        auto solve = [&](int day) -> bool {
            set<pair<int, int> > cur;
            vector<vector<bool> > visited(row, vector<bool>(col, false));

            for (int c = 0; c < col; c++) {
                if (valid(day, 0, c)) cur.insert(make_pair(0, c));
            }
            while (!cur.empty()) {
                auto v = cur.begin();
                auto [r, c] = *v;
                cur.erase(v);
                visited[r][c] = true;
                if (r == row - 1) return true;
                for (int d = 0; d < 4; d++) {
                    int nrow = r + dirs[d], ncol = c + dirs[d + 1];
                    if (nrow < 0 || nrow >= row || ncol < 0 || ncol >= col) continue;
                    if (visited[nrow][ncol]) continue;
                    if (!valid(day, nrow, ncol)) continue;

                    cur.insert(make_pair(nrow, ncol));
                }
            }
            return false;
        };

        int l = 0, r = cells.size();
        int ans = -1;
        while (l <= r) {
            int mid = l + (r - l) / 2;
            if (solve(mid)) {
                ans = mid;
                l = mid + 1;
            } else {
                r = mid - 1;
            }
        }
        return ans;
    }
};

int main() {
    Solution s;
    _print(s.latestDayToCross(2, 2, {{1, 1}, {2, 1}, {1, 2}, {2, 2}}));
    _print(s.latestDayToCross(2, 2, {{1, 1}, {1, 2}, {2, 1}, {2, 2}}));
    _print(s.latestDayToCross(3, 3, {{1, 2}, {2, 1}, {3, 3}, {2, 2}, {1, 1}, {1, 3}, {2, 3}, {3, 2}, {3, 1}}));
}

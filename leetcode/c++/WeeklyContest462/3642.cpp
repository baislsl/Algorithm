#include "common.hpp"

using namespace std;

class Solution {
public:
    vector<vector<int>> reverseSubmatrix(vector<vector<int>>& grid, int x, int y, int k) {
        int m = grid.size(), n = grid[0].size();
        for (int i = x, j = i + k - 1; i < j; i++, j-- ) {
            for (int yy = y; yy < y + k; yy++) {
                swap(grid[i][yy], grid[j][yy]);
            }
        }
        return grid;
    }
};

int main() {
    Solution s;
    _print("a");
}

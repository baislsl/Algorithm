#include "common.hpp"

using namespace std;

class Solution {
public:
    int sortPermutation(const vector<int> &ns) {
        int n = ns.size();
        int k = INT_MAX;
        for (int i = 0; i < n; i++) {
            if (ns[i] != i) k &= i;
        }
        if (k == INT_MAX) return 0;
        return k;
    }
};

int main() {
    Solution s;
    _print(s.sortPermutation({0, 3, 2, 1}));
    _print(s.sortPermutation({0, 1, 3, 2}));
    _print(s.sortPermutation({3, 2, 1, 0}));
}

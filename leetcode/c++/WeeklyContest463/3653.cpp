#include "common.hpp"

using namespace std;

class Solution {
public:
    const int MOD = 1e9 + 7;

    int xorAfterQueries(const vector<int> &_nums, const vector<vector<int> > &queries) {
        vector<long> ns;
        for (auto i: _nums) ns.push_back(i);
        for (auto q: queries) {
            int l = q[0], r = q[1], k = q[2], v = q[3];
            for (int i = l; i <= r; i += k) {
                ns[i] = ns[i] * v % MOD;
            }
        }
        int ans = 0;
        for (auto i: ns) ans ^= i;
        return ans;
    }
};

int main() {
    Solution s;
    _print(s.xorAfterQueries({1,1,1}, {{0,2,1,4}}));
    _print(s.xorAfterQueries({2,3,1,5,4}, {{1,4,2,3},{0,2,1,2}}));
}

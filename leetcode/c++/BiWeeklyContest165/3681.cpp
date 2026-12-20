#include "common.hpp"

using namespace std;

class Solution {
public:
    int maxXorSubsequences(const vector<int> &nums) {
        int N = 32;
        vector<int> bs(N, 0);
        for (auto v: nums) {
            int x = v;
            for (int b = N - 1; b >= 0; b--) {
                if (!(x & (1 << b))) continue;
                if (!bs[b]) {
                    bs[b] = x;
                    break;
                }
                x ^= bs[b];
            }
        }

        int rst = 0;
        for (int b = N - 1; b >= 0; b--) {
            if ((rst ^ bs[b]) > rst) rst ^= bs[b];
        }
        return rst;
    }
};


int main() {
    Solution s;
    _print(s.maxXorSubsequences({8, 9, 10}));
    _print(s.maxXorSubsequences({1, 2, 3}));
    _print(s.maxXorSubsequences({5, 2}));
    _print(s.maxXorSubsequences({3, 8, 2, 6, 4}));
}

#include "common.hpp"

using namespace std;

class Solution {
public:
    const long MOD = 1e9 + 7;

    int countStableSubsequences(const vector<int> &nums) {
        long s11 = 0, s21 = 0, s12 = 0, s22 = 0;
        for (auto v: nums) {
            if (v % 2 == 0) {
                s22 += s12;
                s12 += s21 + s11;
                s12 += 1;
            } else {
                s11 += s21;
                s21 += s12 + s22;
                s21 += 1;
            }
            s11 %= MOD;
            s21 %= MOD;
            s12 %= MOD;
            s22 %= MOD;
        }
        return (s11 + s21 + s12 + s22)%MOD;
    }
};

int main() {
    Solution s;
    _print(s.countStableSubsequences({2, 3, 4, 2}));
    _print(s.countStableSubsequences({1, 3, 5}));
    _print(s.countStableSubsequences({1, 3, 5, 7, 9}));
}

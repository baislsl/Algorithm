#include "common.hpp"

using namespace std;

class Solution {
public:
    using ll = long long;
    ll MOD = 1e9 + 7;

    int countValidStrings(int n, int k) {
        ll rst = 1;
        for (int i = 0; i < n; i++) {
            if (i < k) {
                rst *= 26;
            } else {
                rst *= 25;
            }
            rst = rst % MOD;
        }
        return rst;
    }
};

int main() {
    Solution s;
    _print(s.countValidStrings(3, 1)); // 16250
    _print(s.countValidStrings(3, 2)); // 16900
}

#include "common.hpp"

using namespace std;

class Solution {
public:
    int getLeastFrequentDigit(int n) {
        vector<int> cnt(10, 0);
        while (n) {
            cnt[n%10]++;
            n /= 10;
        }
        int rst = -1, mi = INT_MAX;;
        for (int i = 0; i < 10; i++) {
            if (cnt[i] != 0 && cnt[i] < mi) {
                rst = i;
                mi = cnt[i];
            }
        }
        return rst;

    }
};

int main() {
    Solution s;
    _print(s.getLeastFrequentDigit(1553322));
    _print(s.getLeastFrequentDigit(723344511));
    _print(s.getLeastFrequentDigit(112220));
    _print(s.getLeastFrequentDigit(1122));
}

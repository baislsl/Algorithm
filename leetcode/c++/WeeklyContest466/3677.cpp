#include "common.hpp"

using namespace std;

class Solution {
public:
    int countBinaryPalindromes(long long n) {
        n++;
        vector<int> bt;
        while (n) {
            bt.push_back(n % 2);
            n /= 2;
        }
        reverse(bt.begin(), bt.end());

        int bts = bt.size();
        long ans = 1;
        for (int i = 0; i < bts - 1; i++) {
            int rst = 1;
            int leave = i + 1 - 2;
            if (leave >= 0) {
                rst *= (1 << ((leave + 1) / 2));
            }
            ans += rst;
        }

        for (int i = 1; i < bt.size(); i++) {
            if (bt[i] == 1) {
                int leave = bts - (i + 1) * 2;
                // if (bts % 2 == 1 && bts / 2 == i) {
                //     ans += 1;
                // } else
                if (leave >= 0) {
                    int rst = 1;
                    if (leave > 0) {
                        if (leave % 2 != 0) {
                            rst = 2;
                        }
                        rst *= (1 << (leave / 2));
                    }
                    ans += rst;
                } else {
                    bool fg = true;
                    for (int j = 0, k = bts - 1; j < k; j++, k--) {
                        int lt = bt[j], rt = bt[k];
                        if (k == i) rt = 0;
                        if (k <= i && lt != rt) {
                            fg = false;
                            break;
                        }
                    }
                    if (fg) ans += 1;
                }
            }
        }
        return ans;
    }
};

int main() {
    Solution s;
    _print(s.countBinaryPalindromes(9));
    _print(s.countBinaryPalindromes(0));
    _print(s.countBinaryPalindromes(7));
    _print(s.countBinaryPalindromes(15));
    _print(s.countBinaryPalindromes(1e15));
}

#include "common.hpp"

using namespace std;

class Solution2 {
public:
    int minOperations(string s) {
        vector<bool> fg(26, 0);
        for (auto cc: s) {
            fg[cc - 'a'] = true;
        }

        fg[0] = false;
        int ct = 0;
        for (auto f: fg) {
            if (f) ct++;
        }
        const int N = 26;

        int lt = 0, rt = 0;
        int ans = 0;
        while (ct--) {
            int li = (lt + 1) % N, ctl = 1;
            while (!fg[li]) {
                li = (li + 1) % N;
                ctl++;
            }

            int ri = (rt - 1 + N) % N, ctr = 1;
            while (!fg[ri]) {
                ri = (ri - 1 + N) % N;
                ctr++;
            }

            if (ctl < ctr) {
                lt = li;
            } else {
                rt = ri;
            }
            ans += min(ctl, ctr);
        }
        return ans;
    }
};

class Solution {
public:
    int minOperations(string s) {
        int ans = 0;
        for (auto cc: s) {
            if (cc != 'a') {
                ans = max(ans, 'z' - cc + 1);
            }
        }
        return ans;
    }
};


int main() {
    Solution s;
    _print(s.minOperations("yz"));
    _print(s.minOperations("a"));
    _print(s.minOperations("abzd"));
    _print(s.minOperations("abzx"));
}

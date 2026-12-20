#include "common.hpp"

using namespace std;

class Solution {
public:
    int score(const vector<string> &cards, char x) {
        map<char, int> m1, m2;
        int xx = 0;
        for (auto cd: cards) {
            if (cd[0] == x && cd[1] == x) {
                xx++;
            } else if (cd[0] == x) {
                m1[cd[1]]++;
            } else if (cd[1] == x) {
                m2[cd[0]]++;
            }
        }
        int _mx1 = -1, tot1 = 0;
        for (auto [k, v]: m1) {
            _mx1 = max(_mx1, v);
            tot1 += v;
        }
        int _mx2 = -1, tot2 = 0;
        for (auto [k, v]: m2) {
            _mx2 = max(_mx2, v);
            tot2 += v;
        }
        int ans = -1;

        for (int i = 0; i <= xx; i++) {
            tot1 += i;
            tot2 += xx - i;

            int mx1 = max(_mx1, i);
            int mx2 = max(_mx2, xx - i);
            int add1, add2;
            if (mx1 > tot1 / 2) {
                add1 = tot1 - mx1;
            } else {
                add1 = tot1 / 2;
            }

            if (mx2 > tot2 / 2) {
                add2 = tot2 - mx2;
            } else {
                add2 = tot2 / 2;
            }

            ans = max(ans, add1 + add2);
            tot1 -= i;
            tot2 -= xx - i;
        }

        return ans;
    }
};

int main() {
    Solution s;
    _print(s.score({"ba", "bb"}, 'b'));
    _print(s.score({"aa", "ab", "ba", "ac"}, 'a'));
    _print(s.score({"aa", "ab", "ba"}, 'a'));
    _print(s.score({"aa", "ab", "ba", "ac"}, 'b'));
    _print(s.score({"ab", "be"}, 'b'));
}

#include "common.hpp"

using namespace std;

class Solution {
public:
    using ll = long long;

    long long countNoZeroPairs(long long n) {
        vector<int> dg;
        ll nn = n;
        while (nn) {
            int v = nn % 10;
            dg.push_back(v);
            nn /= 10;
        }

        vector<int> mul(20, 0);
        for (int i = 2; i < 10; i++) {
            mul[i] = i - 1;
        }
        mul[10] = 9; mul[11] = 8; mul[12] = 7; mul[13] = 6; mul[14] = 5; mul[15] = 4;
        mul[16] = 3; mul[17] = 2; mul[18] = 1; mul[19] = 0;

        int len = dg.size();
        vector<pair<ll, ll> > vp(len + 1);
        vp[0] = make_pair(1, 0);

        for (int i = 0; i < len; i++) {
            ll p0 = vp[i].first, p1 = vp[i].second;
            ll c0 = 0, c1 = 0;

            // TODO i== dg.size() - 1
            int tg = dg[i];
            if (tg >= 0) c0 += mul[tg] * p0;
            if (tg - 1 >= 0) c0 += mul[tg - 1] * p1;

            tg += 10;

            c1 += mul[tg] * p0;
            c1 += mul[tg - 1] * p1;

            vp[i + 1] = make_pair(c0, c1);
        }

        ll ans = vp[len].first;
        if (len - 1 > 0) {
            int v = dg[len - 1];
            ans += vp[len - 1].first*2;

            if (v != 1) ans += vp[len - 1].second * 2;
            else ans += vp[len - 1].second;
        }
        auto has0 = [](ll n) {
            while (n) {
                if (n%10 == 0) return true;
                n /= 10;
            }
            return false;
        };

        ll v = 0;
        for (int i = len; i >= 2; i--) {
            v = v*10 + dg[i - 1];
            if (i == len) continue;
            if (!has0(v)) {
                ans += vp[i - 1].first * 2;
            }
            if (!has0(v - 1)) {
                ans += vp[i - 1].second * 2;
            }
        }
        //_print(vp);
        return ans;
    }
};

int main() {
    Solution s;
    _print(s.countNoZeroPairs(21675866140));
    _print(s.countNoZeroPairs(2206384019));
    _print(s.countNoZeroPairs(102));
    _print(s.countNoZeroPairs(19));
    _print(s.countNoZeroPairs(22));
    _print(s.countNoZeroPairs(12));
    _print(s.countNoZeroPairs(20));
    _print(s.countNoZeroPairs(10));
    _print(s.countNoZeroPairs(2));
    _print(s.countNoZeroPairs(3));
    _print(s.countNoZeroPairs(11));
    _print(s.countNoZeroPairs(123));
    _print(s.countNoZeroPairs(static_cast<long long>(1e14) + 14));
}

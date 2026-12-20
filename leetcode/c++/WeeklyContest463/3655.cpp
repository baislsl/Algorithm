#include "common.hpp"

using namespace std;

struct Q {
    int l, r, step, v;
};

class Solution {
    const long MOD = 1e9 + 7;
    using ll = long long;

    ll powmod(ll v, ll a) {
        ll rst = 1, p = v;
        while (a) {
            if (a & 1) rst = rst * p % MOD;
            a >>= 1;
            p = p * p % MOD;
        }
        return rst;
    }

public:
    int xorAfterQueries(const vector<int> &_nums, const vector<vector<int> > &queries) {
        vector<long> ns;
        for (auto i: _nums) ns.push_back(i);
        int n = ns.size(), bucket = sqrt(n) + 1;
        vector<map<int, vector<int> > > st(bucket), et(bucket);
        vector<Q> qr;
        for (int i = 0; i < queries.size(); i++) {
            int l = queries[i][0], r = queries[i][1], step = queries[i][2], v = queries[i][3];
            if (step >= bucket) {
                for (int j = l; j <= r; j += step) {
                    ns[j] = ns[j] * v % MOD;
                }
            } else {
                st[step][l].push_back(qr.size());
                et[step][r].push_back(qr.size());
                qr.push_back(Q{l, r, step, v});
            }
        }
        for (int step = 1; step < bucket; step++) {
            vector<ll> mul(step, 1);
            auto sti = st[step].begin(), eti = et[step].begin();
            for (int i = 0; i < n; i++) {
                if (sti != st[step].end() && sti->first == i) {
                    for (auto qIdx: sti->second) {
                        auto &q = qr[qIdx];
                        int idx = q.l % step;
                        mul[idx] = mul[idx] * q.v % MOD;
                    }
                    ++sti;
                }
                if (eti != et[step].end() && eti->first == i - 1) {
                    for (auto qIdx: eti->second) {
                        auto &q = qr[qIdx];
                        int idx = q.l % step;
                        mul[idx] = mul[idx] * powmod(q.v, MOD - 2) % MOD;
                    }
                    ++eti;
                }
                ns[i] = ns[i] * mul[i % step] % MOD;
            }
        }
        ll ans = 0;
        for (auto i: ns) ans = ans ^ i;
        return ans;
    }
};

int main() {
    Solution s;
    _print(s.xorAfterQueries({562, 62}, {
                                 {0, 1, 2, 7}, {1, 1, 2, 11}, {0, 1, 2, 2}, {1, 1, 1, 11}, {1, 1, 2, 1}, {0, 0, 1, 9},
                                 {0, 1, 2, 4}, {1, 1, 1, 6}, {0, 0, 2, 17}
                             }));
    _print(s.xorAfterQueries({562, 62}, {{0, 1, 1, 7}, {1, 1, 2, 11}}));

    _print(s.xorAfterQueries({1, 1, 1, 1, 1}, {{0, 2, 1, 4}}));
    _print(s.xorAfterQueries({1, 1, 1}, {{0, 2, 1, 4}}));

    _print(s.xorAfterQueries({2, 3, 1, 5, 4}, {{1, 4, 2, 3}, {0, 2, 1, 2}}));
}

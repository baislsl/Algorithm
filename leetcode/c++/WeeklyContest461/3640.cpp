#include "common.hpp"

using namespace std;

class Solution {
public:
    using ll = long long;
    const ll INF = std::numeric_limits<ll>::min();

    struct S {
        int l, r;
        ll s;
        ll lS, rS;
        ll decS;
        bool fg;
    };

    long long maxSumTrionic(const vector<int> &ns) {
        int n = ns.size();
        vector<S> ss;
        int i = 0;
        while (i + 1 < n && ns[i + 1] <= ns[i]) i++;

        bool canF = false;
        while (i < ns.size()) {
            int j = i;
            while (j + 1 < ns.size() && ns[j + 1] > ns[j]) j++;
            if (j == i) {
                i = j + 1;
                continue;
                canF = true;
            }

            S s;
            s.l = i;
            s.r = j;
            s.fg = canF;
            canF = false;
            s.lS = ns[i] + ns[i + 1];
            ll cur = ns[i];
            for (int ii = i + 1; ii <= j; ii++) {
                cur += ns[ii];
                s.lS = max(s.lS, cur);
            }
            s.rS = ns[j] + ns[j - 1];
            cur = ns[j];
            for (int ii = j - 1; ii >= i; ii--) {
                cur += ns[ii];
                s.rS = max(s.rS, cur);
            }

            int k = j;
            while (k + 1 < ns.size() && ns[k + 1] < ns[k]) k++;
            if (k == j) {
                s.decS = INF;
                i = k + 1;
            } else {
                s.decS = 0;
                for (int ii = j + 1; ii < k; ii++) s.decS += ns[ii];
                i = k;
            }

            ss.push_back(s);
        }
        ll ans = std::numeric_limits<ll>::min();
        for (int i = 0; i < ss.size() - 1; i++) {
            if (ss[i + 1].fg || ss[i].decS == INF) continue;
            ans = max(ans, ss[i].rS + ss[i + 1].lS + ss[i].decS);
        }
        return ans;
    }
};

int main() {
    Solution s;
    _print(s.maxSumTrionic({0, -2, -1, -3, 0, 2, -1}));
    _print(s.maxSumTrionic({1, 4, 2, 7}));
    _print(s.maxSumTrionic({3, 7, 1}));
}

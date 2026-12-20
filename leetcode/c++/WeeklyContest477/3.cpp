#include "common.hpp"

using namespace std;

class Solution {
public:
    using ll = long long;
    const ll MOD = 1e9 + 7;

    vector<int> sumAndMultiply(string s, const vector<vector<int> > &queries) {
        int dn = s.size();
        vector<int> id(dn, -1);
        vector<int> ns;
        for (int i = 0; i < s.size(); i++) {
            int v = s[i] - '0';
            if (v != 0) {
                ns.push_back(v);
                id[i] = ns.size() - 1;
            }
        }
        vector<int> idl(dn), idr(dn);
        int last = -1;
        for (int i = 0; i < s.size(); i++) {
            if (id[i] != -1) {
                last = id[i];
            }
            idr[i] = last;
        }
        last = ns.size();
        for (int i = s.size() - 1; i >= 0; i--) {
            if (id[i] != -1) {
                last = id[i];
            }
            idl[i] = last;
        }


        int n = ns.size();
        vector<ll> sum(n + 1);
        vector<ll> x(n + 1);
        sum[0] = 0;
        x[0] = 0;
        for (int i = 1; i <= n; i++) {
            sum[i] = sum[i - 1] + ns[i - 1];
            x[i] = (x[i - 1] * 10 + ns[i - 1]) % MOD;
        }

        vector<ll> mod10(n + 1);
        mod10[0] = 1;
        for (int i = 1; i <= n; i++) {
            mod10[i] = mod10[i - 1] * 10 % MOD;
        }

        vector<int> ans;
        for (auto &query: queries) {
            int lid = query[0], rid = query[1];
            int l = idl[lid], r = idr[rid];
            ll sumr = sum[r + 1], suml = l >= 0 ? sum[l] : 0;
            ll xr = x[r + 1], xl = l >= 0 ? x[l] : 0;
            ll dx = (xr - (xl * mod10[r - l + 1]%MOD) + MOD) % MOD;
            ans.push_back(dx * (sumr - suml + MOD) % MOD);
        }
        return ans;
    }
};

int main() {
    Solution s;
    _print(s.sumAndMultiply("10203004", {{0, 7}, {1, 3}, {4, 6}}));
    _print(s.sumAndMultiply("1000", {{0, 3}, {1, 1}}));
    _print(s.sumAndMultiply("9876543210", {{0, 9}}));
}

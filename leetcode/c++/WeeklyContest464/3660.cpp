#include "common.hpp"

using namespace std;

class Solution {
public:
    vector<int> maxValue(const vector<int> &ns) {
        int n = ns.size();
        vector<int> gt;
        int mx = ns[0], lidx = 0;
        for (int i = 0; i < n; i++) {
            if (ns[i] > mx) {
                mx = ns[i];
                lidx = i;
            }
            gt.push_back(lidx);
        }

        set<pair<int, int> > vp;
        vector<int> lk(n, 0);
        for (int i = n - 1; i >= 0; i--) {
            auto it = vp.lower_bound(make_pair(ns[i], i));
            if (it == vp.begin()) {
                lk[i] = gt[i];
            } else {
                --it;
                lk[i] = it->second;
            }

            if (vp.empty()) {
                vp.insert(make_pair(ns[i], i));
            }
            auto [v, idx] = *vp.begin();
            if (ns[i] < v) {
                vp.emplace(ns[i], i);
            }
        }

        vector<vector<int> > chd(n), chdr(n);
        for (int i = 0; i < n; i++) {
            if (lk[i] != i) {
                chd[lk[i]].push_back(i);
                chdr[i].push_back(lk[i]);
            }
        }

        vector<int> ans(n, -1);
        auto cal = [&](auto &self, set<int> &vis, int mV, int i) {
            if (ans[i] != -1) return ans[i];
            if (lk[i] != i && vis.count(lk[i]) == 0) {
                mV = max(mV, ns[i]);
                vis.insert(lk[i]);
                return self(self, vis, mV, lk[i]);
            }
            mV = max(mV, ns[i]);
            ans[i] = mV;
            return mV;
        };
        for (int i = 0; i < n; i++) {
            set<int> vis;
            ans[i] = cal(cal, vis, -1, i);
        }

        return ans;
    }
};

int main() {
    Solution s;
    _print(s.maxValue({2, 1, 3}));

    _print(s.maxValue({30, 21, 5, 35, 24}));
    _print(s.maxValue({30, 21, 5, 35, 24, 40, 33}));
    _print(s.maxValue({30, 28, 35, 5, 7, 24, 40, 33}));
    _print(s.maxValue({5, 4, 2, 6, 3, 9}));

    _print(s.maxValue({2, 3, 1}));
}

/**
vector<int> maxValue2(const vector<int> &ns) {
        int n = ns.size();
        vector<int> ans(n, 0);
        vector<int> gt;
        int mx = ns[0];
        for (int i = 0; i < n; i++) {
            mx = max(mx, ns[i]);
            gt.push_back(mx);
        }

        set<pair<int, int> > vp;
        for (int i = n - 1; i >= 0; i--) {
            auto it = vp.lower_bound(make_pair(ns[i], i));
            if (it == vp.begin()) {
                ans[i] = gt[i];
            } else {
                --it;
                ans[i] = ans[it->second];
            }

            if (vp.empty()) {
                vp.insert(make_pair(ns[i], i));
            }
            auto [v, idx] = *vp.begin();
            if (ns[i] < v) {
                vp.emplace(ns[i], i);
            }
        }
        return ans;
    }

 */

#include "common.hpp"

using namespace std;

class Solution {
public:
    using ll = long long;

    vector<long long> earliestActivationTimes(int n, const vector<vector<int> > &edges,
                                              const vector<int> &requiredSignals) {
        vector<vector<pair<int, ll> > > eg(n);
        for (auto &e: edges) {
            eg[e[0]].push_back({e[1], e[2]});
        }
        vector<ll> ans(n, -1);
        ans[0] = 0;
        vector<int> sig(n, 0);
        vector<bool> active(n, false);
        multiset<pair<ll, int> > m;
        m.insert(make_pair(0, 0));
        while (!m.empty()) {
            auto it = m.begin();
            auto [t, cur] = *it;
            m.erase(it);
            if (active[cur]) continue;
            if (cur == 0 || ++sig[cur] == requiredSignals[cur]) {
                active[cur] = true;
                ans[cur] = t;
                for (auto [next, delay]: eg[cur]) {
                    m.insert(make_pair(t + delay, next));
                }
            }
        }
        return ans;
    }
};

int main() {
    Solution s;
    // {0,1,1,3}
    _print(s.earliestActivationTimes(4, {{0, 1, 1}, {0, 2, 1}, {1, 3, 2}, {2, 3, 2}}, {3, 1, 1, 2}));

    // {0,1,-1}
    _print(s.earliestActivationTimes(3, {{0, 1, 1}, {0, 2, 1}}, {1, 1, 2}));
    // {0,2,5,6}
    _print(s.earliestActivationTimes(4, {{0, 1, 2}, {1, 2, 3}, {0, 2, 5}, {2, 3, 1}}, {3, 1, 2, 1}));
    // {0,2,-1,-1}
    _print(s.earliestActivationTimes(4, {{0, 1, 2}, {1, 0, 1}, {1, 2, 1}, {2, 3, 1}, {3, 2, 1}}, {3, 1, 2, 1}));
}

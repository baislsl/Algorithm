#include "common.hpp"

using namespace std;

class Solution {
public:
    struct Q {
        int l, r, t, idx;
    };

    vector<int> subarrayMajority(const vector<int> &nums, const vector<vector<int> > &queries) {
        int n = nums.size(), blk = sqrt(n) + 1;

        int qn = queries.size();
        vector<int> ans(qn);
        vector<Q> qs;
        int idx = 0;
        for (auto &q: queries) qs.push_back(Q{q[0], q[1], q[2], idx++});
        sort(qs.begin(), qs.end(), [&](const Q &a, const Q &b) {
            int ba = a.l / blk, bb = b.l / blk;
            if (ba != bb) return ba < bb;
            if (ba & 1) return a.r < b.r;
            else return a.r > b.r;
        });

        set<pair<int, int> > ms;
        map<int, int> fq;
        auto add = [&](int i) {
            int n = -nums[i];
            ms.erase({fq[n], n});
            fq[n]++;
            ms.insert({fq[n], n});
        };
        auto erase = [&](int i) {
            int n = -nums[i];
            ms.erase({fq[n], n});
            if (--fq[n] == 0) {
                fq.erase(n);
            } else {
                ms.insert({fq[n], n});
            }
        };

        int cL = 0, cR = -1;
        for (auto &q: qs) {
            while (cL > q.l) add(--cL);
            while (cR < q.r) add(++cR);
            while (cL < q.l) erase(cL++);
            while (cR > q.r) erase(cR--);

            auto [k, v] = *ms.rbegin();
            int rst = -1;
            if (k >= q.t) rst = -v;
            ans[q.idx] = rst;
        }

        return ans;
    }
};

int main() {
    Solution s;
    _print(s.subarrayMajority({1, 1, 2, 2, 1, 1}, {{0, 5, 4}, {0, 3, 3}, {2, 3, 2}}));
    _print(s.subarrayMajority({3, 2, 3, 2, 3, 2, 3}, {{0, 6, 4}, {1, 5, 2}, {2, 4, 1}, {3, 3, 1}}));
}

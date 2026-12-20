#include "common.hpp"

using namespace std;

class Solution {
public:
    int minSplitMerge(const vector<int> &nums1, const vector<int> &nums2) {
        map<int, int> id;
        int sid = 1;
        for (auto v: nums1) {
            if (!id.count(v)) {
                id[v] = sid++;
            }
        }
        int tg = 0;
        for (auto i: nums2) tg = tg * 10 + id[i];
        int ini = 0;
        for (auto i: nums1) ini = ini * 10 + id[i];
        auto getLr = [](vector<int> &ar, int i, int j) {
            int rst = 0;
            for (int k = i; k <= j; k++) {
                rst = rst * 10 + ar[k];
            }
            return rst;
        };
        auto myadd = [](int i, int j) {
            if (i == 0) return j;
            if (j == 0) return i;
            int mv = log10(j) + 1;
            return i * (int) pow(10, mv) + j;
        };

        map<int, int> step;
        queue<pair<int, int> > q;
        q.push({ini, 0});
        while (!q.empty()) {
            auto pair = q.front();
            int v = pair.first, st = pair.second;
            q.pop();
            if (v == tg) return st;

            vector<int> ar;
            while (v) {
                ar.push_back(v % 10);
                v /= 10;
            }
            reverse(ar.begin(), ar.end());

            assert(ar.size() == nums1.size());
            for (int i = 0; i < ar.size(); i++) {
                for (int j = i; j < ar.size(); j++) {
                    vector<int> nar;
                    for (int k = 0; k < ar.size(); k++) {
                        if (k >= i && k <= j) continue;
                        nar.push_back(ar[k]);
                    }
                    int insert = getLr(ar, i, j);
                    for (int k = 0; k <= nar.size(); k++) {
                        int L = getLr(nar, 0, k - 1);
                        int R = getLr(nar, k, nar.size() - 1);
                        int next = myadd(L, myadd(insert, R));
                        if (!step.count(next)) {
                            q.push({next, st + 1});
                            step[next] = st + 1;
                        }
                    }
                }
            }
        }
        return -1;
    }
};

int main() {
    Solution s;
    _print(s.minSplitMerge({-17, -31}, {-31, -17}));
    _print(s.minSplitMerge({3, 1, 2}, {1, 2, 3}));
    _print(s.minSplitMerge({1, 1, 2, 3, 4, 5}, {5, 4, 3, 2, 1, 1}));
}

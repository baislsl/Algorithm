#include "common.hpp"

using namespace std;


template<typename T>
class SegmentTree {
private:
    int n;
    vector<T> tree;
    function<T(const T &, const T &)> merge;
    T identity;

    void build(const vector<T> &data, int node, int l, int r) {
        if (l == r) {
            tree[node] = data[l];
            return;
        }
        int mid = (l + r) / 2;
        build(data, 2 * node, l, mid);
        build(data, 2 * node + 1, mid + 1, r);
        tree[node] = merge(tree[2 * node], tree[2 * node + 1]);
    }

    void updatePoint(int node, int l, int r, int idx, T val) {
        if (l == r) {
            tree[node] = val;
            return;
        }
        int mid = (l + r) / 2;
        if (idx <= mid)
            updatePoint(2 * node, l, mid, idx, val);
        else
            updatePoint(2 * node + 1, mid + 1, r, idx, val);
        tree[node] = merge(tree[2 * node], tree[2 * node + 1]);
    }

    T queryRange(int node, int l, int r, int ql, int qr) {
        if (qr < l || ql > r) return identity;
        if (ql <= l && r <= qr) return tree[node];
        int mid = (l + r) / 2;
        return merge(
            queryRange(2 * node, l, mid, ql, qr),
            queryRange(2 * node + 1, mid + 1, r, ql, qr)
        );
    }

public:
    SegmentTree(const vector<T> &data,
                function<T(const T &, const T &)> mergeFunc,
                T identityVal)
        : merge(mergeFunc), identity(identityVal) {
        n = data.size();
        tree.resize(4 * n);
        build(data, 1, 0, n - 1);
    }

    void update(int idx, T val) {
        updatePoint(1, 0, n - 1, idx, val);
    }

    // [l, r]
    T query(int l, int r) {
        return queryRange(1, 0, n - 1, l, r);
    }
};

class Solution {
public:
    int minTime(const string &s, const vector<int> &order, int k) {
        int n = s.size();
        auto cal = [&](int t) -> bool {
            vector<int> p(n, 0);
            for (int i = 0; i <= t; i++) {
                assert(0 <= order[i] && order[i] < n);
                p[order[i]] = 1;
            }
            vector<int> id(n, -1);
            int idx = -1;
            for (int i = n - 1; i >= 0; i--) {
                if (p[i] == 1) idx = i;
                id[i] = idx;
            }
            long counter = 0;
            for (int i = 0; i < n; i++) {
                if (id[i] != -1) counter += n - id[i];
            }
            return counter >= k;
        };


        int l = 0, r = n - 1;
        int ans = -1;
        if (!cal(n - 1)) return -1;
        while (l <= r) {
            int mid = (l + r) / 2;
            if (cal(mid)) {
                ans = mid;
                r = mid - 1;
            } else {
                l = mid + 1;
            }
            auto _ = mid;
        }
        return ans;
    }
};

int main() {
    Solution s;
    _print(s.minTime("cat", {0, 2, 1}, 6));
    _print(s.minTime("abb", {1, 0, 2}, 2));
    _print(s.minTime("abc", {1,0,2}, 2));
    _print(s.minTime("xy", {0, 1}, 4));
}

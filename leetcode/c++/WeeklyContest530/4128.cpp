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
    using ll = long long;

    vector<long long> rangeWeightedSum(const vector<int> &nums, const vector<vector<int> > &queries) {
        vector<ll> data1, data2;
        for (int i = 0; i < nums.size(); i++) {
            data1.push_back(nums[i]);
            data2.push_back((ll)nums[i] * i);
        }
        SegmentTree<ll> st1(data1, std::plus<ll>(), 0);
        SegmentTree<ll> st2(data2, std::plus<ll>(), 0);
        vector<ll> rst;
        for (auto q: queries) {
            if (q[0] == 1) {
                int idx = q[1], val = q[2];
                st1.update(idx, val);
                st2.update(idx, (ll)val * idx);
            } else if (q[0] == 2) {
                int l = q[1], r = q[2];
                ll rst1 = st1.query(l, r), rst2 = st2.query(l, r);
                rst.push_back(rst2 - rst1 * l + rst1);
            }
        }
        return rst;
    }
};

int main() {
    Solution s;
    // [14,26,14]
    _print(s.rangeWeightedSum({1, 2, 3, 4, 5}, {{2, 0, 2}, {1, 2, 6}, {2, 1, 3}, {2, 3, 4}}));

    // []
    _print(s.rangeWeightedSum({10, 20}, {{1, 0, 5}, {1, 1, 15}}));

    // [41,6,33,21]
    _print(s.rangeWeightedSum({2, 3, 3, 6}, {{2, 0, 3}, {2, 3, 3}, {1, 3, 4}, {2, 0, 3}, {2, 1, 3}}));
}

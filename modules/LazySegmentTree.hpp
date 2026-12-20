//
// Created by baislsl on 2025/8/3.
//

#ifndef LAZYSEGMENTTREE_HPP
#define LAZYSEGMENTTREE_HPP

#include <bits/stdc++.h>
using namespace std;

/*
懒标记线段树，区间均为 0 起始的闭区间。完全覆盖节点时立刻更新统计值，
将对子节点的修改延迟到下次访问它们时。建树时间和空间 O(n)，更新和查询 O(log n)。
自定义时，apply(cur, tag, len) 更新统计值，lazy_merge(old, next)
按先旧后新的顺序合并标记。has_lazy 单独记录标记是否存在，允许赋值为 0。

    auto sum = LazySegmentTree<int>::createAddLazySegmentTree({1, 2, 3});
    sum.update(0, 1, 2);  // 区间加，得到 3, 4, 3
    assert(sum.query(0, 2) == 10);

    auto mx = LazySegmentTree<int>::createMaxLazySegmentTree({1, 2, 3});
    mx.update(1, 2, 0);   // 最大值和最小值模板均为区间赋值，得到 1, 0, 0
    assert(mx.query(0, 2) == 1);
*/
template<typename T>
class LazySegmentTree {
private:
    int n;
    vector<T> tree;
    vector<T> lazy;
    vector<bool> has_lazy;

    function<T(const T &, const T &)> merge;
    function<T(const T &, const T &, int)> apply;
    function<T(const T &, const T &)> lazy_merge;
    T identity_val;
    T lazy_identity;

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

    void applyTag(int node, int len, T val) {
        tree[node] = apply(tree[node], val, len);
        if (len == 1) return;
        lazy[node] = has_lazy[node] ? lazy_merge(lazy[node], val) : val;
        has_lazy[node] = true;
    }

    void pushDown(int node, int l, int r) {
        if (!has_lazy[node]) return;
        int mid = (l + r) / 2;
        applyTag(2 * node, mid - l + 1, lazy[node]);
        applyTag(2 * node + 1, r - mid, lazy[node]);
        lazy[node] = lazy_identity;
        has_lazy[node] = false;
    }

    void updateRange(int node, int l, int r, int ul, int ur, T val) {
        if (ur < l || ul > r) return;
        if (ul <= l && r <= ur) {
            applyTag(node, r - l + 1, val);
            return;
        }
        pushDown(node, l, r);
        int mid = (l + r) / 2;
        updateRange(2 * node, l, mid, ul, ur, val);
        updateRange(2 * node + 1, mid + 1, r, ul, ur, val);
        tree[node] = merge(tree[2 * node], tree[2 * node + 1]);
    }

    T queryRange(int node, int l, int r, int ql, int qr) {
        if (qr < l || ql > r) return identity_val;
        if (ql <= l && r <= qr) return tree[node];
        pushDown(node, l, r);
        int mid = (l + r) / 2;
        return merge(
            queryRange(2 * node, l, mid, ql, qr),
            queryRange(2 * node + 1, mid + 1, r, ql, qr)
        );
    }

    static T applyFuncMinMax(T, T val, int) {
        return val;
    }

    static T lazyMergeFuncMinMax(T, T newVal) {
        return newVal;
    }

public:
    static LazySegmentTree<T> createAddLazySegmentTree(const vector<T> &data) {
        return LazySegmentTree<T>(data,
                                  std::plus<T>(),
                                  [](T cur, T val, int len) { return cur + val * len; },
                                  std::plus<T>(),
                                  0,
                                  0);
    }

    static LazySegmentTree<T> createMinLazySegmentTree(const vector<T> &data) {
        return LazySegmentTree<T>(data,
                                  [](const T &a, const T &b) { return std::min(a, b); },
                                  applyFuncMinMax,
                                  lazyMergeFuncMinMax,
                                  std::numeric_limits<T>::max(),
                                  0);
    }

    static LazySegmentTree<T> createMaxLazySegmentTree(const vector<T> &data) {
        return LazySegmentTree<T>(data,
                                  [](const T &a, const T &b) { return std::max(a, b); },
                                  applyFuncMinMax,
                                  lazyMergeFuncMinMax,
                                  std::numeric_limits<T>::lowest(),
                                  0);
    }

    LazySegmentTree(const vector<T> &data,
                    function<T(const T &, const T &)> mergeFunc,
                    function<T(const T &, const T &, int)> applyFunc,
                    function<T(const T &, const T &)> lazyMergeFunc,
                    T identityVal,
                    T lazyIdentity)
        : merge(mergeFunc), apply(applyFunc), lazy_merge(lazyMergeFunc),
          identity_val(identityVal), lazy_identity(lazyIdentity) {
        n = data.size();
        tree.assign(4 * data.size(), identity_val);
        lazy.assign(4 * data.size(), lazy_identity);
        has_lazy.assign(4 * data.size(), false);
        if (n) build(data, 1, 0, n - 1);
    }

    void update(int l, int r, T val) {
        if (!n || l > r) return;
        updateRange(1, 0, n - 1, l, r, val);
    }

    T query(int l, int r) {
        if (!n || l > r) return identity_val;
        return queryRange(1, 0, n - 1, l, r);
    }
};

#endif //LAZYSEGMENTTREE_HPP

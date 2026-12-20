#ifndef FENWICKTREE_HPP
#define FENWICKTREE_HPP

#include <bits/stdc++.h>

/*
树状数组（Fenwick Tree / BIT）

适用于单点增减、动态区间和，也可以把每个位置当作一个值的出现次数。
对外下标从 0 开始。内部从 1 开始，lowbit(i) = i & -i，
tree[i] 保存以 i 结尾、长度为 lowbit(i) 的一段和。
例如内部前缀 1..7 可拆成 7、5..6、1..4 三段。
查询时不断减去 lowbit，更新时不断加上 lowbit，访问所有包含该点的段。
建树时按下标递增把已算好的段累加到父节点，每个节点只上传一次。

建树 O(n)，空间 O(n)，add、prefixSum、query、lowerBound 均为 O(log n)。
T 要能容纳区间和。只有 lowerBound 要求各位置的值非负，它利用前缀和
单调性，从高位到低位尝试跳过总和仍小于目标的整段。

示例 1  单点增减和闭区间查询
    std::vector<int> a = {3, 1, 4, 1, 5};
    FenwickTree<long long> bit(a);
    assert(bit.query(1, 3) == 6);
    bit.add(2, -2);  // 树中下标 2 的值从 4 变成 2，原数组 a 不变
    assert(bit.prefixSum(2) == 6);
    assert(bit.query(2, 4) == 8);

示例 2  按出现次数找第 k 小的数，k 从 1 开始
    FenwickTree<int> freq(6);
    freq.add(2, 2);
    freq.add(5, 1);  // 有序序列为 2, 2, 5
    assert(freq.lowerBound(2) == 2);
    assert(freq.lowerBound(3) == 5);
    assert(freq.lowerBound(4) == 6);  // 不存在，返回数组长度
*/
template<typename T>
class FenwickTree {
private:
    int n;
    std::vector<T> tree;

public:
    explicit FenwickTree(int n) : n(n), tree(n + 1) {
    }

    template<typename U = T>
    explicit FenwickTree(const std::vector<U> &data) : FenwickTree(data.size()) {
        for (int i = 1; i <= n; ++i) {
            tree[i] += data[i - 1];
            int parent = i + (i & -i);
            if (parent <= n) tree[parent] += tree[i];
        }
    }

    void add(int idx, T delta) {
        assert(0 <= idx && idx < n);
        for (int i = idx + 1; i <= n; i += i & -i) tree[i] += delta;
    }

    // [0, r]，r = -1 时返回 0
    T prefixSum(int r) const {
        assert(-1 <= r && r < n);
        T sum = T();
        for (int i = r + 1; i > 0; i -= i & -i) sum += tree[i];
        return sum;
    }

    T query(int l, int r) const {
        return prefixSum(r) - prefixSum(l - 1);
    }

    // 要求每个元素非负。返回首个前缀和 >= target 的下标，不存在则返回 n。
    int lowerBound(T target) const {
        int idx = 0, step = 1;
        while (step <= n / 2) step <<= 1;
        for (; step > 0; step >>= 1) {
            int next = idx + step;
            if (next <= n && tree[next] < target) {
                target -= tree[next];
                idx = next;
            }
        }
        return idx;
    }
};

#endif //FENWICKTREE_HPP

//
// Created by baislsl on 2025/7/7.
//

#ifndef SPARSETABLE_HPP
#define SPARSETABLE_HPP


#include <bits/stdc++.h>
using namespace std;

/*
稀疏表，适用于不更新的数组。st[k][i] 表示从 i 开始长度为 2^k 的区间。
每一层由上一层相邻的两个半区间合并得到。查询时选取不超过区间长度的
最大二次幂，从左右两端各覆盖一段。这两段可能重叠，合并操作必须满足
结合律和幂等性，即 f(x, x) = x。适合 min、max、gcd，不能直接用于求和。
预处理时间和空间 O(n log n)，闭区间查询 O(1)，非法区间抛出 out_of_range。

    SparseTable<int> mn({5, 2, 7, 1}, [](int a, int b) { return min(a, b); });
    assert(mn.query(0, 2) == 2);
    SparseTable<int> mx({5, 2, 7, 1}, [](int a, int b) { return max(a, b); });
    assert(mx.query(1, 3) == 7);
*/
template<typename T>
class SparseTable {
private:
    vector<vector<T> > st;
    vector<int> log2s;
    function<T(const T &, const T &)> combine;
    int n;

public:
    SparseTable(const vector<T> &nums, function<T(const T &, const T &)> combine)
        : combine(combine), n(nums.size()) {
        log2s.assign(n + 1, 0);
        for (int i = 2; i <= n; ++i) log2s[i] = log2s[i / 2] + 1;
        if (!n) return;
        st.resize(log2s[n] + 1);
        st[0] = nums;
        for (int k = 1; k <= log2s[n]; ++k) {
            int len = 1 << k;
            st[k].reserve(n - len + 1);
            for (int i = 0; i <= n - len; ++i) {
                st[k].push_back(combine(st[k - 1][i], st[k - 1][i + len / 2]));
            }
        }
    }

    T query(int l, int r) const {
        if (l < 0 || l > r || r >= n) throw out_of_range("SparseTable::query");
        int k = log2s[r - l + 1];
        return combine(st[k][l], st[k][r - (1 << k) + 1]);
    }
};


#endif //SPARSETABLE_HPP

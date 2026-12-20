//
// Created by baislsl on 2025/7/24.
//

#ifndef COMB_HPP
#define COMB_HPP
#include <bits/stdc++.h>
using namespace std;

/*
杨辉三角求组合数。构造参数 n 是行数，预处理第 0 到 n-1 行。
从 m 个元素选 k 个，按是否选最后一个元素分成两类，得到递推式
C(m, k) = C(m-1, k-1) + C(m-1, k)。只存储 k <= m 的部分。
预处理时间和空间 O(n²)，查询 O(1)。正模数可为合数，非正模数表示精确计算。
精确模式要求所有预处理的值都能用 T 表示，否则抛出 overflow_error。

    Comb<long long> exact(65);
    assert(exact(5, 2) == 10 && exact(3, 4) == 0);
    Comb<int> modular(100, 6);
    assert(modular(5, 2) == 4 && modular(4, 2) == 0);
 */

template<typename T>
class Comb {
private:
    vector<vector<T> > C;

public:
    Comb(int n) : Comb(n, 0) {
    }

    Comb(int n, T mod)
        : C(n) {
        for (int i = 0; i < n; ++i) {
            C[i].resize(i + 1);
            C[i][0] = C[i][i] = mod == 1 ? 0 : 1;
            for (int j = 1; j < i; ++j) {
                T a = C[i - 1][j], b = C[i - 1][j - 1];
                // 先比较再加，避免 a + b 在取模之前溢出。
                if (mod > 0 && a >= mod - b) C[i][j] = a - (mod - b);
                else if (a > numeric_limits<T>::max() - b) throw overflow_error("Comb");
                else C[i][j] = a + b;
            }
        }
    }

    T operator()(int m, int k) const {
        if (k < 0 || k > m) return 0;
        return C.at(m)[k];
    }
};


#endif //COMB_HPP

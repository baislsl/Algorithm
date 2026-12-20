#ifndef PREFIXSUM2D_HPP
#define PREFIXSUM2D_HPP

#include <bits/stdc++.h>

/*
二维前缀和（2D Prefix Sum）

适用于矩阵固定、反复查询子矩形元素和的题目。输入矩阵每行长度必须相同。
sum[i][j] 表示前 i 行、前 j 列的元素总和，额外的第 0 行和第 0 列全为 0。
建表时维护当前行的前缀和 row，累加到上一行对应列的前缀和上。
查询闭区间 [r1, r2] × [c1, c2] 时，从右下角前缀中减去上方和左方两块，
再加回被减了两次的左上角。坐标顺序为左上角行列、右下角行列。

m 行 n 列的矩阵预处理时间和空间均为 O(mn)，每次查询 O(1)。
T 是累加类型，输入元素为 int 时也可以使用 long long 避免求和溢出。

示例 1  查询整个矩阵和其中的两列
    std::vector<std::vector<int> > a = {{1, -2, 3}, {4, 5, 6}};
    PrefixSum2D<long long> sum(a);
    assert(sum.query(0, 0, 1, 2) == 17);
    assert(sum.query(0, 1, 1, 2) == 12);  // -2 + 3 + 5 + 6

示例 2  在 0/1 网格中统计矩形内障碍数
    PrefixSum2D<int> walls({{1, 0, 0}, {0, 0, 1}, {1, 0, 1}});
    assert(walls.query(0, 1, 2, 1) == 0);  // 中间一列可通行
    assert(walls.query(1, 1, 2, 2) == 2);
*/
template<typename T>
class PrefixSum2D {
private:
    std::vector<std::vector<T> > sum;

public:
    template<typename U = T>
    explicit PrefixSum2D(const std::vector<std::vector<U> > &matrix) {
        int m = matrix.size(), n = m ? matrix[0].size() : 0;
        sum.assign(m + 1, std::vector<T>(n + 1));
        for (int i = 0; i < m; ++i) {
            assert(matrix[i].size() == matrix[0].size());
            T row = T();
            for (int j = 0; j < n; ++j) {
                row += matrix[i][j];
                sum[i + 1][j + 1] = sum[i][j + 1] + row;
            }
        }
    }

    T query(int r1, int c1, int r2, int c2) const {
        return sum[r2 + 1][c2 + 1] - sum[r1][c2 + 1]
               - sum[r2 + 1][c1] + sum[r1][c1];
    }
};

#endif //PREFIXSUM2D_HPP

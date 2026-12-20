#ifndef COORDINATECOMPRESSION_HPP
#define COORDINATECOMPRESSION_HPP

#include <bits/stdc++.h>

/*
坐标离散化（Coordinate Compression）

当值域很大但出现的不同值很少时，可用连续下标代替原值来建树状数组或线段树。
先排序去重，再用 lower_bound 查找第一个不小于 x 的位置。相同值映射到
相同下标，大小关系保持不变。排名之差不能直接当作原坐标间的距离。
n 个输入中有 m 个不同值，预处理 O(n log n)，空间 O(n)，
rank 查询 O(log m)，用下标还原原值 O(1)。

示例 1  压缩含重复值和负数的坐标
    CoordinateCompression<int> ys({30, -5, 30, 8});
    assert(ys.size() == 3);
    assert(ys.rank(-5) == 0 && ys.rank(30) == 2);
    assert(ys[2] - ys[1] == 22);  // 用原坐标计算距离

示例 2  统计半开区间 [lo, hi) 内不同坐标的个数
    CoordinateCompression<int> xs({2, 4, 4, 7, 10});
    int lo = 3, hi = 10;
    assert(xs.rank(hi) - xs.rank(lo) == 2);  // 4 和 7
    assert(xs.rank(11) == xs.size());  // 此时不能用返回值访问 xs
*/
template<typename T>
class CoordinateCompression {
private:
    std::vector<T> values;

public:
    explicit CoordinateCompression(const std::vector<T> &data) : values(data) {
        std::sort(values.begin(), values.end());
        values.erase(std::unique(values.begin(), values.end()), values.end());
    }

    int size() const {
        return values.size();
    }

    // 严格小于 x 的不同值个数，x 可以不在原数组中。
    int rank(const T &x) const {
        return std::lower_bound(values.begin(), values.end(), x) - values.begin();
    }

    T operator[](int idx) const {
        return values[idx];
    }
};

#endif //COORDINATECOMPRESSION_HPP

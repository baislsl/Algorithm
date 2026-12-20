#ifndef LIS_HPP
#define LIS_HPP

#include <bits/stdc++.h>

/*
最长递增子序列（Longest Increasing Subsequence）

子序列允许跳过元素，但必须保持原下标顺序。默认严格递增，传入 false
可求最长不下降子序列。返回一组最优解的下标，空数组返回空结果。

按原顺序遍历。对于每种长度，只需保留末尾值最小的方案，因为它最容易
接上后面的元素。tail 按末尾值有序，严格递增时二分找首个 >= 当前值的位置，
不下降时找首个 > 当前值的位置。替换该位置，或在末尾扩展一个新长度。
tail 中各位置可能来自不同方案，因此用 prev 记录每次选中的前驱，
最后从最长方案的末尾回溯。时间 O(n log n)，空间 O(n)。

示例 1  恢复一条严格递增子序列
    std::vector<int> a = {3, 1, 2, 2, 5};
    auto idx = LIS<int>::indices(a);
    std::vector<int> seq;
    for (int i: idx) seq.push_back(a[i]);
    assert(seq == std::vector<int>({1, 2, 5}));

示例 2  相等元素能否同时选入
    std::vector<int> a = {2, 2, 2, 3};
    assert(LIS<int>::indices(a).size() == 2);
    assert(LIS<int>::indices(a, false).size() == 4);
*/
template<typename T>
class LIS {
public:
    // 返回一组最优解在原数组中的下标，按从小到大排列。
    static std::vector<int> indices(const std::vector<T> &data, bool strict = true) {
        std::vector<int> tail, prev(data.size(), -1);
        auto less = [&](int i, int j) { return data[i] < data[j]; };
        for (int i = 0; i < static_cast<int>(data.size()); ++i) {
            // tail[k] 记录长度为 k + 1 的子序列中最小末尾元素的下标。
            auto it = strict ? std::lower_bound(tail.begin(), tail.end(), i, less)
                             : std::upper_bound(tail.begin(), tail.end(), i, less);
            if (it != tail.begin()) prev[i] = *(it - 1);
            if (it == tail.end()) tail.push_back(i);
            else *it = i;
        }

        std::vector<int> result;
        for (int i = tail.empty() ? -1 : tail.back(); i != -1; i = prev[i]) {
            result.push_back(i);
        }
        std::reverse(result.begin(), result.end());
        return result;
    }
};

#endif //LIS_HPP

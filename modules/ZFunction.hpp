#ifndef ZFUNCTION_HPP
#define ZFUNCTION_HPP

#include <bits/stdc++.h>

/*
Z 函数（扩展 KMP）

z[i] 表示 s 与从位置 i 开始的后缀的最长公共前缀长度。约定非空串
z[0] = n，空串返回空数组。可用于模式匹配、寻找重复周期和前后缀。

从左到右维护已知匹配中右端点最远的区间 [l, r]，该段与等长前缀相同。
若 i 落在区间内，则可以复用 z[i-l]，但只保证到 r 为止的字符匹配，
故从 min(z[i-l], r-i+1) 开始继续比较。每次成功向外扩展都会推进
最右边界，每个位置最多再失败一次，因此总时间 O(n)，结果数组占 O(n)。

示例 1  查找所有匹配，包括相互重叠的匹配。分隔符不能出现在两个串中
    std::string pattern = "aba", text = "ababa";
    auto z = ZFunction::compute(pattern + "#" + text);
    std::vector<int> positions;
    for (int i = 0; i < static_cast<int>(text.size()); ++i) {
        if (z[pattern.size() + 1 + i] == static_cast<int>(pattern.size()))
            positions.push_back(i);
    }
    assert(positions == std::vector<int>({0, 2}));

示例 2  判断字符串能否由长度为 p 的前缀重复拼成（0 < p < n）
    std::string s = "abcabcabc";
    int p = 3, n = s.size();
    auto z = ZFunction::compute(s);
    assert(n % p == 0 && z[p] == n - p);
*/
class ZFunction {
public:
    static std::vector<int> compute(const std::string &s) {
        int n = s.size();
        std::vector<int> z(n);
        if (n == 0) return z;
        z[0] = n;
        // [l, r] 是已知与前缀匹配且右端点最远的区间。
        for (int i = 1, l = 0, r = 0; i < n; ++i) {
            if (i <= r) z[i] = std::min(r - i + 1, z[i - l]);
            while (i + z[i] < n && s[z[i]] == s[i + z[i]]) ++z[i];
            if (i + z[i] - 1 > r) {
                l = i;
                r = i + z[i] - 1;
            }
        }
        return z;
    }
};

#endif //ZFUNCTION_HPP

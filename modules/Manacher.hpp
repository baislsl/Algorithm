#ifndef MANACHER_HPP
#define MANACHER_HPP

#include <bits/stdc++.h>

/*
Manacher 回文串算法

适用于最长回文子串和大量静态区间回文查询。分别计算奇数长度和偶数长度
的回文半径，无需在原串中插入分隔符。
  odd[i] = k   表示以 i 为中心的最长回文为 [i-k+1, i+k-1]，长度 2k-1。
  even[i] = k  表示以 i-1 和 i 之间为中心的最长回文为 [i-k, i+k-1]，长度 2k。

两次扫描都维护右端点最远的回文区间 [l, r]。若新中心在区间内，
利用对称中心的半径得到初值，截断到右边界后再逐字符向两侧扩展。
每次成功向区间外扩展都会推进右边界，因此总预处理时间和空间均为 O(n)。
查询非空闭区间时，只需判断对应中心的半径能否覆盖两端，耗时 O(1)。
longestLength() 也为 O(1)，空串返回 0。

示例 1  偶数长度回文
    Manacher m("cabbad");
    assert(m.longestLength() == 4);
    assert(m.isPalindrome(1, 4));   // abba
    assert(!m.isPalindrome(0, 4));  // cabba

示例 2  奇数长度回文与单字符
    Manacher m("banana");
    assert(m.longestLength() == 5);  // anana
    assert(m.isPalindrome(2, 4));    // nan
    assert(m.isPalindrome(0, 0));
*/
class Manacher {
private:
    // odd[i] 以 i 为中心，包含中心字符。even[i] 以 i-1 和 i 之间为中心。
    std::vector<int> odd, even;
    int longest = 0;

public:
    explicit Manacher(const std::string &s) : odd(s.size()), even(s.size()) {
        int n = s.size();
        for (int i = 0, l = 0, r = -1; i < n; ++i) {
            int k = i > r ? 1 : std::min(odd[l + (r - i)], r - i + 1);
            while (i - k >= 0 && i + k < n && s[i - k] == s[i + k]) ++k;
            odd[i] = k;
            longest = std::max(longest, 2 * k - 1);
            if (i + k - 1 > r) {
                l = i - k + 1;
                r = i + k - 1;
            }
        }
        for (int i = 0, l = 0, r = -1; i < n; ++i) {
            int k = i > r ? 0 : std::min(even[l + (r - i) + 1], r - i + 1);
            while (i - k - 1 >= 0 && i + k < n && s[i - k - 1] == s[i + k]) ++k;
            even[i] = k;
            longest = std::max(longest, 2 * k);
            if (i + k - 1 > r) {
                l = i - k;
                r = i + k - 1;
            }
        }
    }

    bool isPalindrome(int l, int r) const {
        int len = r - l + 1, mid = l + len / 2;
        if (len % 2) return odd[mid] >= len / 2 + 1;
        return even[mid] >= len / 2;
    }

    int longestLength() const {
        return longest;
    }
};

#endif //MANACHER_HPP

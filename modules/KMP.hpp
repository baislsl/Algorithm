#ifndef KMP_HPP
#define KMP_HPP

#include <bits/stdc++.h>

/*
KMP 字符串匹配。find(obj, src) 返回模式串 obj 在文本 src 中的所有起点，
下标从 0 开始，允许匹配重叠。沿用原约定，空模式串返回空数组。

pre[i] 是 obj 前 i 个字符的最长相等真前后缀长度。已匹配 k 个字符时
发生失配，保留这段匹配的最长相等前后缀，令 k = pre[k]，文本指针无需回退。
完整匹配后同样回退 k，以便继续查找重叠的匹配。
时间 O(模式串长度 + 文本长度)，除结果外额外空间 O(模式串长度)。

    auto a = KMP::find("aba", "ababa");  // {0, 2}
    auto b = KMP::find("aa", "aaaa");    // {0, 1, 2}
*/
class KMP {
private:
    static std::vector<std::size_t> computePrefix(const std::string &obj) {
        std::vector<std::size_t> pre(obj.size() + 1);
        for (std::size_t i = 1, k = 0; i < obj.size(); ++i) {
            while (k && obj[k] != obj[i]) k = pre[k];
            if (obj[k] == obj[i]) ++k;
            pre[i + 1] = k;
        }
        return pre;
    }

public:
    static std::vector<std::size_t> find(const std::string &obj, const std::string &src) {
        std::vector<std::size_t> result;
        if (obj.empty() || obj.size() > src.size()) return result;
        auto pre = computePrefix(obj);
        for (std::size_t i = 0, k = 0; i < src.size(); ++i) {
            while (k && obj[k] != src[i]) k = pre[k];
            if (obj[k] == src[i]) ++k;
            if (k == obj.size()) {
                result.push_back(i + 1 - k);
                k = pre[k];
            }
        }
        return result;
    }
};

#endif //KMP_HPP

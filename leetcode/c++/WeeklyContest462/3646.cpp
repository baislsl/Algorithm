#include "common.hpp"

using namespace std;

class Solution2 {
public:
    using ll = long long;

    vector<vector<int> > getP(int n) {
        vector<vector<int> > cadi;

        // 2, 4, 6, 8
        // 1, 3, 5, 7, 9
        vector<int> cadi1{2, 4, 6, 8};
        for (int i = 0; i < (1 << cadi1.size()); i++) {
            int rst = 0;
            vector<int> cadi2;
            for (int j = 0; j < cadi1.size(); j++) {
                if (i & (1 << j)) {
                    rst += cadi1[j];
                    cadi2.push_back(cadi1[j]);
                }
            }
            if (rst == n - n % 2) {
                if (n % 2 == 1) {
                    for (auto i: vector<int>{1, 3, 5, 7, 9}) {
                        vector<int> cad{i};
                        for (auto j: cadi2) cad.push_back(j);
                        cadi.push_back(cad);
                    }
                } else {
                    cadi.push_back(cadi2);
                }
            }
        }
        return cadi;
    }

    long long specialPalindrome(long long num) {
        auto getCadi = [&](int n) -> vector<vector<int> > {
            vector<vector<int> > cadi;

            // 2, 4, 6, 8
            // 1, 3, 5, 7, 9
            vector<int> cadi1{2, 4, 6, 8};
            if (n % 2 == 0) {
                for (int i = 0; i < (1 << cadi1.size()); i++) {
                    int rst = 0;
                    vector<int> cadi2;
                    for (int j = 0; j < cadi1.size(); j++) {
                        if (i & (1 << j)) {
                            rst += cadi1[j];
                            cadi2.push_back(cadi1[j]);
                        }
                    }
                    if (rst == n) cadi.push_back(cadi2);
                }
            } else {
                for (auto st: vector<int>{1, 3, 5, 7, 9}) {
                    for (int i = 0; i < (1 << cadi1.size()); i++) {
                        int rst = st;
                        vector<int> cadi2{st};
                        for (int j = 0; j < cadi1.size(); j++) {
                            if (i & (1 << j)) {
                                rst += cadi1[j];
                                cadi2.push_back(cadi1[j]);
                            }
                        }
                        if (rst == n) cadi.push_back(cadi2);
                    }
                }
            }

            return cadi;
        };
        long long rst = std::numeric_limits<long long>::max();

        function<void(map<int, int> &cadi, int n, vector<int> &cur, int curIdx)> dfs = [&
                ](map<int, int> &cadi, int n, vector<int> &cur, int curIdx) {
            // TODO cut

            if (curIdx == n / 2) {
                if (n % 2 == 1) {
                    for (auto [k, v]: cadi) {
                        if (v % 2 == 1) cur[curIdx++] = k;
                    }
                }
                ll ans = 0;
                for (int i = 0; i < curIdx; i++) ans = ans * 10 + cur[i];
                int i = curIdx - 1;
                if (n % 2 == 1) i--;
                for (; i >= 0; i--) ans = ans * 10 + cur[i];
                if (ans > num) rst = min(rst, ans);
                return;
            }

            for (auto [k, v]: cadi) {
                if (v >= 2) {
                    cadi[k] -= 2;
                    cur[curIdx] = k;
                    dfs(cadi, n, cur, curIdx + 1);
                    cadi[k] += 2;
                }
            }
        };

        int n = 0;
        int tmp = num;
        while (tmp > 0) {
            tmp /= 10;
            n++;
        }
        if (n == 0) n++;
        for (; ; n++) {
            auto cadi = getCadi(n);
            for (auto &cad: cadi) {
                map<int, int> m;
                for (auto i: cad) {
                    if (i % 2 == 0) m[i] = i;
                    else m[i] = i;
                }
                vector<int> cur(n + 1);
                dfs(m, n, cur, 0);
            }
            if (rst != std::numeric_limits<long long>::max()) return rst;
        }
    }
};

class Solution {
    using ll = long long;

public:
    bool nextPerm(vector<int> &nums) {
        int n = nums.size();
        int inc = n - 1;
        while (inc - 1 >= 0 && nums[inc - 1] >= nums[inc]) inc--;
        if (inc <= 0) return false;

        int swp = inc;
        while (swp + 1 < n && nums[swp + 1] > nums[inc - 1]) swp++;
        swap(nums[inc - 1], nums[swp]);
        reverse(nums.begin() + inc, nums.end());
        return true;
    }

    long long specialPalindrome(long long num) {
        vector<ll> sp;
        for (int mask = 1; mask < (1 << 9); mask++) {
            vector<int> dig;
            for (int i = 0; i < 9; i++) {
                if (mask & (1 << i)) dig.push_back(i + 1);
            }
            int totalLen = 0, odd = 0;
            for (auto i: dig) {
                if (i % 2 == 1) odd++;
                totalLen += i;
            }
            if (odd > 1 || totalLen > 18) continue;

            int mid = -1;
            vector<int> perm;
            for (auto i: dig) {
                for (int j = 0; j < i / 2; j++) perm.push_back(i);
                if (i % 2 == 1) mid = i;
            }

            do {
                ll rst = 0;
                for (int i = 0; i < perm.size(); i++) rst = rst * 10 + perm[i];
                if (mid > 0) rst = rst * 10 + mid;
                for (int i = perm.size() - 1; i >= 0; i--) rst = rst * 10 + perm[i];
                sp.push_back(rst);
                //} while (nextPerm(perm));
            } while (std::next_permutation(perm.begin(), perm.end()));
        }
        sort(sp.begin(), sp.end());
        auto it = std::upper_bound(sp.begin(), sp.end(), num);
        return *it;
    }
};

int main() {
    Solution s;
    _print(s.specialPalindrome(216));
    _print(s.specialPalindrome(338));
    _print(s.specialPalindrome(2));
    _print(s.specialPalindrome(33));
    _print(s.specialPalindrome(123));
    _print(s.specialPalindrome(4563242347));
    _print(s.specialPalindrome(001023123));
    _print(s.specialPalindrome(0));
}

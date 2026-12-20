//
// Created by baislsl on 2025/8/7.
//

#include "common.hpp"

class Solution {
public:
    string getPermutation(int n, int k) {
        vector<int> perm(n + 1);
        perm[0] = perm[1] = 1;
        for (int i = 2; i <= n; i++) perm[i] = perm[i - 1] * i;

        string ans = "";
        set<int> s;
        for (int i = 1; i <= n; i++) s.insert(i);

        while (s.size() != 1) {
            int nn = s.size();
            int first = (k - 1) / perm[nn - 1];
            k -= first * perm[nn - 1];
            auto it = s.begin();
            while (first--) ++it;

            ans += to_string(*it);
            s.erase(it);
        }
        ans += to_string(*s.begin());

        return ans;
    }
};

int main() {
    Solution s;
    _print(s.getPermutation(3, 3));
    _print(s.getPermutation(4, 9));
    _print(s.getPermutation(3, 1));
    _print(string(4, 'b'));
}

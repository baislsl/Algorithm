#include "common.hpp"

using namespace std;

class Solution {
public:
    string  (string s, int k) {
        int n = s.size();
        vector<pair<int,int>> vp(n + 1);
        vector<int> ar(n + 1, n);
        int idx = 0;
        for (int i = 0; i < n; i++) {
            ar[idx] = s[i];
            pair<int,int> pr = (idx == 0) ? make_pair(0, 0) : vp[idx - 1];
            if (s[i] == ')') {
                pr.second++;
            } else {
                if (pr.second == 0) {
                    pr.first++;
                } else {
                    pr.second = 0;
                    pr.first = 1;
                }
            }
            vp[idx] = pr;
            if (pr.first >= k && pr.second == k) {
                idx -= 2*k;
            }
            idx++;
        }
        string ans = "";
        for (int i = 0; i < idx; i++) {
            ans += ar[i];
        }
        return ans;

    }
};

int main() {
    Solution s;
    _print(s.removeSubstring("(())", 1));
    _print(s.removeSubstring("(()())", 1));
    _print(s.removeSubstring("(()(", 1));
    _print(s.removeSubstring("((()))()()()", 3));
}

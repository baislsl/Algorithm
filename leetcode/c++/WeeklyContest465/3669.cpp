#include "common.hpp"

using namespace std;

class Solution {
public:
    vector<int> minDifference(int n, int k) {
        if (k == 1) {
            return vector<int>{n};
        }
        vector<int> ans{n};
        int minDiff = n - 1;
        for (int i = 1; i < k; i++) ans.push_back(1);

        for (int i = 1; i <= sqrt(n) + 2; i++) {
            if (n % i != 0) continue;
            auto tmp = minDifference(n / i, k - 1);
            tmp.push_back(i);
            sort(tmp.begin(), tmp.end());
            int diff = tmp[k - 1] - tmp[0];
            if (diff < minDiff) {
                minDiff = diff;
                ans = tmp;
            }
        }
        return ans;
    }
};

int main() {
    Solution s;
    _print(s.minDifference(100, 2));
    _print(s.minDifference(12, 3));
    _print(s.minDifference(12, 2));
    _print(s.minDifference(44, 3));
}

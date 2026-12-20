#include "common.hpp"

using namespace std;

class Solution {
public:
    using ll = long long;

    int minRemoval(const vector<int> &nums, int k) {
        vector<ll> ns;
        for (auto i: nums) ns.push_back(i);

        sort(ns.begin(), ns.end());
        int n = ns.size();
        int i = 0, j = 0;
        int ans = 1;
        while (i < n && j < n) {
            while (j + 1 < n && ns[j + 1] <= ns[i] * k) j++;
            ans = max(ans, j - i + 1);
            i++;
        }
        return n - ans;
    }
};

int main() {
    Solution s;
    _print(s.minRemoval({1, 34, 23}, 2));
    _print(s.minRemoval({2, 1, 5}, 2));
    _print(s.minRemoval({1, 6, 2, 9}, 3));
    _print(s.minRemoval({4, 6}, 2));
}

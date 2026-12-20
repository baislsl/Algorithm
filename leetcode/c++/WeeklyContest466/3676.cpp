#include "common.hpp"

using namespace std;

class Solution {
public:
    long long impl(const vector<int> &ns) {
        vector<int> ar(ns.size());
        int arIdx = 0;
        long long rst = 0;
        map<int, int> mp;
        for (int i = 0; i < ns.size(); i++) {
            mp[ns[i]] = i;
        }
        for (int i = 0; i < ns.size(); ++i) {
            // ns[i] < ns[tg]
            // -ns[i] > -ns[tg]
            auto iter = std::lower_bound(ar.begin(), ar.begin() + arIdx, -ns[i]);
            arIdx = iter - ar.begin();
            if (arIdx != 0 && i != mp[-ar[arIdx - 1]] + 1) {
                rst += 1;
            }
            ar[arIdx++] = -ns[i];
        }
        return rst;
    }

    long long bowlSubarrays(const vector<int> &nums) {
        long long ans = impl(nums);
        auto n2 = nums;
        reverse(n2.begin(), n2.end());
        ans += impl(n2);
        return ans;
    }
};

int main() {
    Solution s;
    _print(s.bowlSubarrays({2, 5, 3, 1, 4}));
    _print(s.bowlSubarrays({5, 1, 2, 3, 4}));
    _print(s.bowlSubarrays({1000000000, 999999999, 999999998}));
    _print(s.bowlSubarrays({}));
}

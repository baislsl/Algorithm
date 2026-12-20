#include "common.hpp"

using namespace std;

class Solution {
    using ll = long long;

public:
    long long perfectPairs(const vector<int> &nums) {
        vector<long> ns;
        for (auto i: nums) ns.push_back(abs(i));
        sort(ns.begin(), ns.end(), [&](long a, long b) {
            return abs(a) < abs(b);
        });

        ll ans = 0;
        for (int i = 0; i < ns.size(); ++i) {
            long tg = abs(ns[i] * 2);
            auto it = std::upper_bound(ns.begin(), ns.end(), tg);
            int dis = it - ns.begin() - 1;
            //_print(i, dis, dis - i);
            ans += dis - i;
        }
        return ans;
    }
};

int main() {
    Solution s;
    _print(s.perfectPairs({0, 1, 2, 3}));
    _print(s.perfectPairs({-3, 2, -1, 4}));
    _print(s.perfectPairs({1, 10, 100, 1000}));
}

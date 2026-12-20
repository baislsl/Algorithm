#include "common.hpp"

using namespace std;

class Solution {
public:
    long long maxTotal(const vector<int> &value, const vector<int> &limit) {
        int n = value.size();
        map<int, multiset<int> > m;
        for (int i = 0; i < n; ++i) {
            m[limit[i]].insert(value[i]);
        }

        long long ans = 0;
        for (auto &[lt, val]: m) {
            auto it = val.rbegin();
            int ct = lt;
            while (ct-- && it != val.rend()) {
                ans += *it;
                ++it;
            }
        }
        return ans;
    }
};

int main() {
    Solution s;
    _print(s.maxTotal({3,5,8}, {2,1,3}));
}

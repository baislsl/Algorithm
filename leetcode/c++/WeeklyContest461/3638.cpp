#include "common.hpp"

using namespace std;

class Solution {
public:
    int maxBalancedShipments(const vector<int> &weight) {
        int n = weight.size();
        int ans = 0;
        for (int i = 0; i < n; ) {
            int j = i;
            int mx = weight[j];
            while (j + 1 < n) {
                j++;
                mx = max(mx, weight[j]);
                if (weight[j] < mx) break;
            }
            if (weight[j] < mx) ans++;
            i = j + 1;
        }
        return ans;
    }
};

int main() {
    Solution s;
    _print(s.maxBalancedShipments({2,5,1,4,3}));
    _print(s.maxBalancedShipments({4, 4}));
}

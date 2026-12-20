#include "common.hpp"

using namespace std;

class Solution {
public:
    bool isTrionic(const vector<int>& ns) {
        int i = 0;
        int j = i;
        while (j + 1 < ns.size() && ns[j + 1] > ns[j]) j++;
        int k = j;
        while (k + 1 < ns.size() && ns[k + 1] < ns[k]) k++;
        int m = k;
        while (m + 1 < ns.size() && ns[m + 1] > ns[m]) m++;
        return i < j && j < k && k < m && m == ns.size() - 1;
    }
};

int main() {
    Solution s;
    _print(s.isTrionic({1,3,5,4,2,6}));
    _print(s.isTrionic({2, 1, 3}));
    _print(s.isTrionic({3,7,1}));
}

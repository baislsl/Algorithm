#include "common.hpp"

using namespace std;

class Solution {
public:
    long long sumAndMultiply(int n) {
        long long x = 0, sum = 0;
        vector<int> ns;
        while (n) {
            int v = n % 10;
            n /= 10;
            if (v != 0) {
                sum += v;
                ns.push_back(v);
            }
        }

        for (auto it = ns.rbegin(); it != ns.rend(); it++) {
            x = x * 10 + *it;
        }
        return x * sum;
    }
};

int main() {
    Solution s;
    _print(s.sumAndMultiply(10203004));
    _print(s.sumAndMultiply(1000));
}

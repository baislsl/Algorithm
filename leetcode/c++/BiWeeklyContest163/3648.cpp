#include "common.hpp"

using namespace std;

class Solution {
public:
    int minSensors(int n, int m, int k) {
        int p = 2 * k + 1;
        return ((n + p - 1)/p)*((m + p - 1)/p);
    }
};

int main() {
    Solution s;
    _print(s.minSensors(5, 5, 1));
    _print(s.minSensors(2, 2, 2));
}

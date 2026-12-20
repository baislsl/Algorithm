#include "common.hpp"

using namespace std;

class Solution {
public:
    int gcdOfOddEvenSums(int n) {
        int v1 = 0, v2 = 0;
        for (int i = 0; i < n; i++) {
            v1 += i * 2 + 1;
            v2 += i * 2 + 2;
        }
        return std::gcd(v1, v2);
    }
};

int main() {
    Solution s;
    _print(s.gcdOfOddEvenSums(4));
    _print(s.gcdOfOddEvenSums(5));
}

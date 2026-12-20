#include "common.hpp"

using namespace std;

class Solution {
public:
    bool scoreBalance(string s) {
        int sm = 0;
        for (auto cc : s) sm += cc - 'a' + 1;
        if (sm % 2 != 0) return false;
        int tg = 0;
        for (auto cc : s) {
            tg += cc - 'a' + 1;
            if (tg == sm/2) return true;
        }
        return false;
    }
};

int main() {
    Solution s;
    _print(s.scoreBalance("adcb"));
    _print(s.scoreBalance("bace"));
    _print(s.scoreBalance("edb"));
    _print(s.scoreBalance("bb"));
}

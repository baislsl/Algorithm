#include "common.hpp"

using namespace std;

class Solution {
public:
    int rev(int i) {
        vector<int> as;
        if (i == 0) return 0;
        while (i) {
            as.push_back(i % 10);
            i = i / 10;
        }
        int rst = 0;
        for (auto v: as) {
            rst = rst * 10 + v;
        }
        return rst;
    }

    int findMirrorException(const vector<int> &ns) {
        set<int> ss(ns.begin(), ns.end());
        for (auto i: ss) {
            if (ss.find(rev(i)) == ss.end()) return i;
        }
        return -1;
    }
};

int main() {
    Solution s;
    _print(s.findMirrorException({19,18,18,18,91}));
    _print(s.findMirrorException({7}));
}

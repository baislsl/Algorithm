#include "common.hpp"

using namespace std;

class Solution {
public:
    bool partitionArray(vector<int>& ns, int k) {
        map<int, int> ss;
        if (ns.size()%k != 0) return false;
        for (auto v : ns) {
            if (++ss[v] > ns.size()/k) return false;
        }
        return true;

    }
};

int main() {
    Solution s;
    _print();
}

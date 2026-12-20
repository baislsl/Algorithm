#include "common.hpp"

using namespace std;

class Solution {
public:
    vector<int> recoverOrder(const vector<int>& order,const vector<int>& friends) {
        set<int> s(friends.begin(), friends.end());
        vector<int> ans;
        for (auto i : order) {
            if (s.count(i)) ans.push_back(i);
        }
        return ans;
    }
};

int main() {
    Solution s;
    _print(s.recoverOrder({3,1,2,5,4},{1,3,4}));
    _print(s.recoverOrder({1,4,5,3,2},{2,5}));
}

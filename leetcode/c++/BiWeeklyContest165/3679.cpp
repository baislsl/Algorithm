#include "common.hpp"

using namespace std;

class Solution {
public:
    int minArrivalsToDiscard(const vector<int> &arrivals, int w, int m) {
        int n = arrivals.size();
        int ans = 0;
        vector<bool> kept(n, false);
        map<int, int> ct;
        for (int i = 0; i < n; i++) {
            int remove = i - w;
            if (remove >= 0 && kept[remove]) {
                ct[arrivals[remove]]--;
            }

            if (ct[arrivals[i]] == m) {
                ans++;
                kept[i] = false;
            } else {
                ct[arrivals[i]]++;
                kept[i] = true;
            }
        }
        return ans;
    }
};

int main() {
    Solution s;
    _print(s.minArrivalsToDiscard({1, 2, 1, 3, 1}, 4, 2));
    _print(s.minArrivalsToDiscard({1, 2, 3, 3, 3, 4}, 3, 2));
    _print(s.minArrivalsToDiscard({1, 2, 3, 3, 3, 4, 3, 3}, 3, 2));
    _print(s.minArrivalsToDiscard({1, 2, 3, 3, 3, 4, 3, 3, 3}, 3, 2));
}

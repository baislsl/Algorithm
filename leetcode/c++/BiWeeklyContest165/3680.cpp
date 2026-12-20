#include "common.hpp"

using namespace std;

/*
0, 1
2, 3
1, 0
3, 2


2n*(n-1)

2n*(n+1)

4n

*/

class Solution {
public:
    vector<vector<int> > generateSchedule(int n) {
        if (n <= 4) return {};
        vector<vector<int> > res{
            {0, 1}, {2, 3}, {0, 4}, {1, 2}, {3, 4}, {0, 2}, {1, 3}, {2, 4}, {0, 3}, {1, 4}, {2, 0}, {3, 1}, {4, 0},
            {2, 1}, {4, 3}, {1, 0}, {3, 2}, {4, 1}, {3, 0}, {4, 2}
        };

        for (int i = 5; i < n; i++) {
            vector<vector<int> > tmp;
            set<pair<int, int> > cadi;
            for (int j = 0; j <= i - 1; j++) {
                cadi.insert({j, i});
                cadi.insert({i, j});
            }

            for (int i = 0; i < res.size(); i++) {
                set<int> ss;
                if (i - 1 >= 0) {
                    ss.insert(res[i - 1][0]);
                    ss.insert(res[i - 1][1]);
                }
                ss.insert(res[i][0]);
                ss.insert(res[i][1]);

                auto it = cadi.begin();
                while (it != cadi.end() && (ss.count(it->first) || ss.count(it->second))) ++it;
                if (it != cadi.end()) {
                    tmp.push_back({it->first, it->second});
                    cadi.erase(it);
                }
                tmp.push_back(res[i]);
            }

            swap(tmp, res);
            assert(cadi.empty());
        }

        return res;
    }
};

int main() {
    Solution s;
    _print(s.generateSchedule(3));
    _print(s.generateSchedule(5));
    _print(s.generateSchedule(6));
    _print(s.generateSchedule(20));
    for (int i = 2; i <= 50; i++) s.generateSchedule(i);
}

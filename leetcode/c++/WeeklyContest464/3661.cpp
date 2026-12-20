#include "common.hpp"

using namespace std;

class Solution {
public:
    int maxWalls(const vector<int> &_robots, const vector<int> &_distance, const vector<int> &_walls) {
        auto robots = _robots, distance = _distance, walls = _walls;
        sort(walls.begin(), walls.end());
        int n = robots.size();
        vector<pair<int, int> > rd;
        for (int i = 0; i < n; i++) {
            rd.emplace_back(robots[i], distance[i]);
        }
        sort(rd.begin(), rd.end());

        auto get = [&](int l, int r) -> int {
            if (l > r) return 0;
            auto it1 = lower_bound(walls.begin(), walls.end(), l);
            auto it2 = upper_bound(walls.begin(), walls.end(), r);
            return std::distance(it1, it2);
        };

        int lastRb = INT_MIN, lastDis = 0;
        int lw = 0, rw = 0, lastRdis = INT_MIN;
        for (int i = 0; i < n; i++) {
            int rob = rd[i].first, dis = rd[i].second;
            int nlw = lw + get(max(rob - dis, lastRb + 1), rob);
            int nlw2 = rw + get(max(rob - dis, lastRdis + 1), rob);

            int nextG = INT_MAX;
            if (i + 1 < n) nextG = min(nextG, rd[i + 1].first - 1);
            int rdis = min(rob + dis, nextG);

            int nrw = lw + get(rob, rdis);
            int nrw2 = rw + get(rob, rdis);
            lw = max(nlw2, nlw);
            rw = max(nrw2, nrw);
            lastRb = rob;
            lastDis = dis;
            lastRdis = rdis;
        }
        return max(lw, rw);
    }
};

int main() {
    Solution s;
    _print(s.maxWalls(vector<int>{10, 2}, vector<int>{5, 1}, vector<int>{5, 2, 7}));
    _print(s.maxWalls(vector<int>{1, 2}, vector<int>{100, 1}, vector<int>{10}));
}

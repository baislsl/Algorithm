#include "common.hpp"

using namespace std;

/**
i, n - i

0, k -- + k
1, k - 1 -- + k - 2

... - k - 2
.. - k


k,
- k + 2
 */
class Solution {
public:
    int solveDp(int n0,  int n1, int k) {
        int n = n0 + n1;
        vector<bool> visited(n + 1, false);
        vector<int> step(n + 1, INT_MAX);
        queue<int> q;
        q.push(n0);
        step[n0] = 0;
        while (!q.empty()) {
            int i0 = q.front(); q.pop();
            int i1 = n - i0;
            int st = step[i0];
            if (i0 == 0) return step[i0];
            for (int i = max(0, k - i1), j = k - i; i <= k && i <= i0; i++, j--) {
                if (i > i0 || j > i1) continue;
                // i <= i0,
                // j <= i1
                // k - i <= i1
                // i0 >= i >= k - i1
                int nx = i0 - i + j;
                if (st + 1 < step[nx]) {
                    step[nx] = st + 1;
                    q.push(nx);

                }
            }
        }
        return -1;
    }

    int solveLoop(int n0, int n1, int k) {
        int n = n0 + n1;
        if (n0 == 0) return 0;
        set<int> s1, s2;
        for (int i = 0; i <= n; i++) {
            s1.insert(i);
        }
        s2.insert(n0);
        s1.erase(n0);

        int step = 0, fg = true;
        while (fg) {
            step++;
            vector<int> mov;
            for (auto i : s1) {
                for (int j : s2) {
                    // j -> i
                    int d = (j - i + k)/2;
                    if ((j - i + k) % 2 == 0 && d >= 0 && d <= k) {
                        // d, k - d
                        // j - d + k - d  == i
                        int v1 = d, v2 = k - d;
                        if (v1 <= j && v2 <= n - j) {
                            if (i == 0) return step;
                            mov.push_back(i);
                            break;
                        }

                    }
                }
            }
            set<int> s3;
            for (auto i : mov) {
                s1.erase(i);
                s3.insert(i);
            }
            swap(s2, s3);
            fg = mov.size() != 0;
        }
        return -1;
    }

    int minOperations(const string &s, int k) {
        int n0 = 0, n1 = 0;
        for (auto cc: s) {
            if (cc == '0') {
                n0++;
            } else {
                n1++;
            }
        }

        if (k < 2*sqrt(s.size())) {
            return solveDp(n0, n1, k);
        } else {
            return solveLoop(n0, n1, k);
        }
    }
};

int main() {
    Solution s;
    _print(s.minOperations("0000", 4));

    _print(s.minOperations("1100", 4));
    _print(s.minOperations("001", 3));
    _print(s.minOperations("110", 1));
    _print(s.minOperations("0101", 3));
    _print(s.minOperations("101", 2));
    _print(s.minOperations("1", 1));
}

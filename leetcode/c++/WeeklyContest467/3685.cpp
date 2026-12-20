#include "common.hpp"

using namespace std;

void print(vector<bool> arr) {
    for (auto i: arr) {
        cout << i << " ";
    }
    cout << endl;
}

class Solution {
public:
    vector<bool> subsequenceSumAfterCapping(const vector<int> &_nums, int k) {
        auto nums = _nums;
        int n = nums.size();
        vector<bool> mp(k + 1, false);
        mp[0] = true;
        sort(nums.begin(), nums.end());

        int idx = 0;
        vector<bool> ans;
        for (int i = 1; i <= n; i++) {
            vector<int> mov;
            while (idx < n && nums[idx] < i) {
                mov.push_back(nums[idx++]);
            }

            int dec = n - idx;
            vector<bool> nmp(k + 1, false);

            for (auto v: mov) {
                if (v >= nmp.size()) continue;
                nmp[v] = true;
                for (int i = 0; i < mp.size(); i++) {
                    if (mp[i] && i + v < nmp.size()) {
                        nmp[i + v] = true;
                    }
                }
                for (int j = 0; j < nmp.size(); j++) {
                    if (nmp[j]) mp[j] = true;
                }
            }
            bool res = false;
            for (int j = 0; j < mp.size(); j++) {
                if (mp[j] && (k - j) % i == 0 && (k - j) / i <= dec) {
                    res = true;
                }
            }

            ans.push_back(res);
        }
        return ans;
    }
};

int main() {
    Solution s;

    _print(s.subsequenceSumAfterCapping({1,2,3,4,5}, 3));
    _print(vector<int>{1, 4});
    _print(s.subsequenceSumAfterCapping({5, 7, 3, 5, 5, 6, 5}, 16));
    _print(s.subsequenceSumAfterCapping({4, 3, 2, 4}, 5));
    _print(s.subsequenceSumAfterCapping({1, 2, 3, 4, 5}, 3));
}

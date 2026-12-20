#include "common.hpp"

using namespace std;

template<typename T>
class SparseTable {
private:
    vector<vector<T> > st;
    vector<int> log2s;
    function<T(const T &, const T &)> combine;
    int n;

public:
    SparseTable(const vector<T> &nums, function<T(const T &, const T &)> combine)
        : combine(combine), n(nums.size()) {
        int maxLog = log2(n) + 1;
        st.assign(n, vector<T>(maxLog));
        log2s.assign(n + 1, 0);

        for (int i = 2; i <= n; ++i) log2s[i] = log2s[i / 2] + 1;

        for (int i = 0; i < n; ++i) st[i][0] = nums[i];

        for (int j = 1; (1 << j) <= n; ++j) {
            for (int i = 0; i + (1 << j) <= n; ++i) {
                st[i][j] = this->combine(st[i][j - 1], st[i + (1 << (j - 1))][j - 1]);
            }
        }
    }

    T query(int l, int r) {
        int k = log2s[r - l + 1];
        return combine(st[l][k], st[r - (1 << k) + 1][k]);
    }
};

class Solution {
public:
    using ll = long long;
    long long maxTotalValue(const vector<int>& nums, int k) {
        int n = nums.size();
        SparseTable<int> stmi(nums, [&](int l, int r) { return min(l, r); });
        SparseTable<int> stmx(nums, [&](int l, int r) { return max(l, r); });


        set<pair<int,int>> st;
        vector<int> idx(n, n - 1);
        for (int i = 0; i < n - 1; i ++) {
            int j = idx[i];
            int mi = stmi.query(i, j), mx = stmx.query(i, j);
            st.insert(make_pair(mx - mi, i));
        }

        ll ans = 0;
        while (!st.empty() && k != 0) {
            auto it = st.rbegin();
            int v = it->first, i = it->second;
            ans += v;
            k--;
            st.erase(make_pair(it->first, it->second));


            if (--idx[i] > i) {
                int mi = stmi.query(i, idx[i]), mx = stmx.query(i, idx[i]);
                st.insert(make_pair(mx - mi, i));
            }
        }

        return ans;

    }
};

int main() {
    Solution s;
    _print(s.maxTotalValue({9,9,37}, 1));
    _print(s.maxTotalValue({5,39,36,16,42,5,8}, 10));
    _print(s.maxTotalValue({18, 36, 6}, 6));
    _print(s.maxTotalValue({4, 2, 5, 1}, 5));
    _print(s.maxTotalValue({1, 3, 2}, 2));
    _print(s.maxTotalValue({4, 2, 5, 1, 6}, 3));
}

//
// Created by baislsl on 2025/8/7.
//
#include "common.hpp"

const double E = 1e-4;

vector<double> range(double a, double b) {
    vector<double> res;
    res.push_back(a + b);
    res.push_back(a - b);
    res.push_back(b - a);
    res.push_back(a * b);
    if (fabs(a) > E) res.push_back(b / a);
    if (fabs(b) > E) res.push_back(a / b);
    return res;
}

class Solution {
public:
    bool judgePoint24(const vector<int> &cards) {
        bool ans = false;
        std::function<void(const multiset<int> &, const set<double> &)> dfs = [&
                ](const multiset<int> &cadi, const set<double> &ss) {
            if (ans) return;
            if (cadi.empty()) {
                for (auto v: ss) {
                    if (fabs(v - 24) < E) {
                        ans = true;
                    }
                }
                return;
            }

            vector<pair<double, multiset<int> > > v;
            for (auto a: cadi) {
                multiset<int> s(cadi.begin(), cadi.end());
                s.erase(s.find(a));
                v.push_back(make_pair(a, s));
            }

            vector<pair<int, int> > vp;
            if (cadi.size() == 2) {
                vp.push_back(make_pair(*cadi.begin(), *cadi.rbegin()));
            } else if (cadi.size() == 3) {
                auto it = cadi.begin();
                int a = *it++;
                int b = *it++;
                int c = *it++;
                vp.push_back(make_pair(a, b));
                vp.push_back(make_pair(a, c));
                vp.push_back(make_pair(c, b));
            }
            for (auto [a, b]: vp) {
                multiset<int> s(cadi.begin(), cadi.end());
                s.erase(s.find(a));
                s.erase(s.find(b));
                for (double c: range(a, b)) {
                    v.push_back(make_pair(c, s));
                }
            }

            for (auto &[b, ncadi]: v) {
                auto _ = ncadi;
                auto _2 = b;
                set<double> nss;
                for (auto a: ss) {
                    for (double c: range(a, b)) {
                        nss.insert(c);
                    }
                }
                dfs(ncadi, nss);
            }
        };
        for (int i = 0; i < cards.size(); i++) {
            set<double> ss;
            ss.insert(cards[i]);
            multiset<int> cadi;
            for (int j = 0; j < cards.size(); j++) if (j != i) cadi.insert(cards[j]);
            dfs(cadi, ss);
        }
        return ans;
    }
};

int main() {
    Solution s;
    _print(s.judgePoint24({3, 4, 6, 7}));
    _print(s.judgePoint24({1, 9, 1, 2}));
    _print(s.judgePoint24({3, 9, 7, 7}));
    _print(s.judgePoint24({1, 1, 5, 9}));
    _print(s.judgePoint24({4, 1, 8, 7}));
    _print(s.judgePoint24({1, 2, 1, 2}));
}

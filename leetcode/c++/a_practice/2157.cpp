//
// Created by baislsl on 2025/8/4.
//
#include "common.hpp"

using namespace std;

class DSU {
private:
    std::vector<int> parent;
    std::vector<int> rank;

public:
    DSU(int n) {
        parent.resize(n);
        rank.resize(n, 0);
        iota(parent.begin(), parent.end(), 0);
    }

    int find(int x) {
        if (parent[x] != x) {
            parent[x] = find(parent[x]);
        }
        return parent[x];
    }

    bool unite(int x, int y) {
        int rootX = find(x);
        int rootY = find(y);

        if (rootX == rootY) return false;

        if (rank[rootX] < rank[rootY]) {
            parent[rootX] = rootY;
        } else if (rank[rootX] > rank[rootY]) {
            parent[rootY] = rootX;
        } else {
            parent[rootY] = rootX;
            rank[rootX] += 1;
        }
        return true;
    }
};

class Solution {
public:
    vector<int> groupStrings(const vector<string> &_words) {
        map<string, int> mcounter;
        for (auto s: _words) {
            sort(s.begin(), s.end());
            mcounter[s]++;
        }
        vector<int> words;
        vector<int> counter;
        unordered_map<int, int> mwords;
        for (auto &[s, cnt]: mcounter) {
            int v = 0;
            for (auto cc: s) {
                v |= (1 << (cc - 'a'));
            }
            mwords[v] = words.size();
            words.push_back(v);
            counter.push_back(cnt);
        }

        DSU dsu = DSU(words.size());
        int group = words.size();
        for (int i = 0; i < words.size(); i++) {
            vector<int> cadi;
            vector<int> zeros;
            for (int j = 0; j < 26; j++) {
                if (!(words[i] & (1 << j))) {
                    zeros.push_back(j);
                }
            }
            for (int j = 0; j < 26; j++) {
                int v = words[i] ^ (1 << j);
                cadi.push_back(v);
                if (words[i] & (1 << j)) {
                    int k = words[i] - (1 << j);
                    for (int jj: zeros) {
                        if (jj == j) continue;
                        cadi.push_back(k | (1 << jj));
                    }
                }
            }
            for (auto v: cadi) {
                if (mwords.find(v) != mwords.end()) {
                    int ii = mwords[v];
                    if (dsu.unite(i, ii)) {
                        group--;
                    }
                }
            }
        }
        vector<int> mgroup(words.size(), 0);
        int ans = 0;
        for (int i = 0; i < words.size(); i++) {
            int parent = dsu.find(i);
            mgroup[parent] += counter[i];
            ans = max(ans, mgroup[parent]);
        }
        return {group, ans};
    }
};

int main() {
    Solution s;
    _print(s.groupStrings({"a", "b", "ab", "cde"}));
    _print(s.groupStrings({"a", "ab", "abc"}));
    _print(s.groupStrings({"a", "b"}));
}

//
// Created by baislsl on 2025/7/7.
//

#ifndef DSU_HPP
#define DSU_HPP

#include <bits/stdc++.h>

/*
并查集，维护编号为 0 到 n-1 的元素所属的连通分量。
find 在回溯时将路径上的节点直接接到根，unite 将秩较小的树挂到较大的树下。
初始化 O(n)，查找和合并均摊 O(α(n))，查询分量数 O(1)。

    DSU dsu(4);
    dsu.unite(0, 1);  // true，剩余 3 个分量
    dsu.unite(1, 0);  // false，重复合并不会减少分量数
    dsu.unite(1, 2);
    assert(dsu.find(0) == dsu.find(2) && dsu.groupCount() == 2);
*/
class DSU {
private:
    std::vector<int> parent;
    std::vector<int> rank;
    int group;

public:
    DSU(int n) : parent(n), rank(n), group(n) {
        std::iota(parent.begin(), parent.end(), 0);
    }

    int find(int x) {
        if (parent[x] != x) {
            parent[x] = find(parent[x]);
        }
        return parent[x];
    }

    int groupCount() const {
        return group;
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
        group--;

        return true;
    }
};

#endif //DSU_HPP

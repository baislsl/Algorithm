#ifndef LCA_HPP
#define LCA_HPP

#include <bits/stdc++.h>

/*
倍增求最近公共祖先（Lowest Common Ancestor）

输入为一棵树的邻接表，顶点从 0 开始，默认根为 0。可以传入无向边，
也可以只保留从父到子的边。所有查询节点都必须能从根到达。

先用 BFS 求深度和直接父节点。令 up[k][v] 表示 v 向上跳 2^k 步的位置，
连续跳两次 2^(k-1) 步就能得到它。表中根的父节点设为根，查询第 k 个
祖先时另用深度判断是否越界。
查询时先把较深的点提升到相同深度。若两点不同，就从大到小尝试跳跃，
仅在跳完后两点仍不同时才跳。最后两点的直接父节点就是最近公共祖先。
路径边数等于两个深度之和减去公共祖先深度的两倍。
预处理时间和空间 O(n log n)，每次查询 O(log n)。

示例 1  求两个节点的分叉点和距离
    LCA tree({{1, 2}, {0, 3, 4}, {0}, {1}, {1}});
    assert(tree.query(3, 4) == 1);
    assert(tree.query(3, 2) == 0);
    assert(tree.distance(3, 2) == 3);  // 3 -> 1 -> 0 -> 2

示例 2  指定 2 为根，查询链 2 -> 1 -> 0 上的祖先
    LCA tree({{}, {0}, {1}}, 2);
    assert(tree.kthAncestor(0, 0) == 0);
    assert(tree.kthAncestor(0, 2) == 2);
    assert(tree.kthAncestor(0, 3) == -1);  // 超出根节点
    assert(tree.query(0, 1) == 1);
*/
class LCA {
private:
    std::vector<int> depth;
    std::vector<std::vector<int> > up;  // up[k][v] 为 v 向上 2^k 步的祖先

public:
    explicit LCA(const std::vector<std::vector<int> > &adj, int root = 0)
        : depth(adj.size(), -1) {
        int n = adj.size();
        if (n == 0) return;
        assert(0 <= root && root < n);
        int levels = 1;
        while ((1LL << levels) < n) ++levels;
        up.assign(levels, std::vector<int>(n, root));
        std::queue<int> q;
        depth[root] = 0;
        q.push(root);
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (int v: adj[u]) {
                if (depth[v] != -1) continue;
                depth[v] = depth[u] + 1;
                up[0][v] = u;
                q.push(v);
            }
        }
        for (int k = 1; k < levels; ++k) {
            for (int v = 0; v < n; ++v) {
                up[k][v] = up[k - 1][up[k - 1][v]];
            }
        }
    }

    // k = 0 返回自身，超过根节点返回 -1。
    int kthAncestor(int v, int k) const {
        if (k < 0 || k > depth[v]) return -1;
        for (int i = 0; k; ++i, k >>= 1) {
            if (k & 1) v = up[i][v];
        }
        return v;
    }

    int query(int u, int v) const {
        assert(depth[u] >= 0 && depth[v] >= 0);
        if (depth[u] < depth[v]) std::swap(u, v);
        u = kthAncestor(u, depth[u] - depth[v]);
        if (u == v) return u;
        for (int k = static_cast<int>(up.size()) - 1; k >= 0; --k) {
            if (up[k][u] != up[k][v]) {
                u = up[k][u];
                v = up[k][v];
            }
        }
        return up[0][u];
    }

    // 两点间路径的边数
    int distance(int u, int v) const {
        return depth[u] + depth[v] - 2 * depth[query(u, v)];
    }
};

#endif //LCA_HPP

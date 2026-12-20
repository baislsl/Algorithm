#ifndef KRUSKAL_HPP
#define KRUSKAL_HPP

#include <bits/stdc++.h>
#include "DSU.hpp"

/*
Kruskal 最小生成树

用于以最小总成本连通无向图。每条无向边只添加一次，允许负权和重边。
顶点从 0 开始，T 用于边权和总权值。依赖同目录下的 DSU.hpp。

按边权从小到大扫描，用并查集维护已选边形成的连通分量。若一条边两端
已经连通，加入它就会成环，直接跳过。否则它是连接当前分量与外部的
最轻边之一，可以选入最小生成树。每选中一条边，连通分量数减一。
若扫描完仍有多个分量，每个分量得到各自的最小生成树。
n 个点、m 条边，时间 O(n + m log m)，总空间 O(n + m)。

示例 1  选取两条便宜的边，并取出实际方案
    Kruskal<long long> g(3);
    g.addEdge(0, 1, 7);
    g.addEdge(0, 2, 2);
    g.addEdge(1, 2, 3);
    auto mst = g.build();
    assert(mst.components == 1 && mst.weight == 5);
    assert(mst.edges.size() == 2 && mst.edges[0].weight == 2);

示例 2  图不连通时返回森林，不能把森林总权当作连通全部点的代价
    Kruskal<int> g(4);
    g.addEdge(0, 1, -2);
    g.addEdge(2, 3, 6);
    auto forest = g.build();
    assert(forest.components == 2 && forest.weight == 4);
*/
template<typename T>
class Kruskal {
public:
    struct Edge {
        int u, v;
        T weight;
    };

    struct Result {
        T weight;
        std::vector<Edge> edges;
        int components;
    };

private:
    int n;
    std::vector<Edge> edges;

public:
    explicit Kruskal(int n) : n(n) {
    }

    void addEdge(int u, int v, T weight) {
        edges.push_back({u, v, weight});
    }

    Result build() {
        std::sort(edges.begin(), edges.end(), [](const Edge &a, const Edge &b) {
            return a.weight < b.weight;
        });
        DSU dsu(n);
        Result result{T(), {}, n};
        for (const auto &edge: edges) {
            if (!dsu.unite(edge.u, edge.v)) continue;
            result.weight += edge.weight;
            result.edges.push_back(edge);
            if (--result.components == 1) break;
        }
        return result;
    }
};

#endif //KRUSKAL_HPP

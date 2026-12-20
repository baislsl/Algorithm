#ifndef DIJKSTRA_HPP
#define DIJKSTRA_HPP

#include <bits/stdc++.h>

/*
Dijkstra 单源最短路

适用于所有边权非负的图，允许零权边、重边和自环。顶点编号为 0 到 n-1。
addEdge(u, v, w) 只添加 u 到 v 的边。query(source) 返回源点到所有点的
最短距离，不可达的位置为 std::numeric_limits<T>::max()，有限距离需小于它。

从源点开始，用小根堆维护候选的 (距离, 顶点)。每次取出距离最小的顶点，
由于边权非负，经过尚未处理的顶点无法再缩短这段距离。尝试经它更新所有
出边的终点，更短时将新距离入堆。旧记录出堆时通过与 dist 比较直接跳过。
加法前检查剩余范围，避免大权值相加溢出。
n 个点、m 条有向边，每次查询 O(n + m log(m + 1))，总空间 O(n + m)。

示例 1  有向图中经过中转点更短，另有孤立点
    Dijkstra<long long> g(4);
    g.addEdge(0, 1, 9);
    g.addEdge(0, 2, 2);
    g.addEdge(2, 1, 3);
    auto d = g.query(0);
    assert(d[1] == 5 && d[2] == 2);
    assert(d[3] == std::numeric_limits<long long>::max());

示例 2  无向边要双向添加，可反复更换源点
    Dijkstra<int> g(2);
    g.addEdge(0, 1, 7);
    g.addEdge(1, 0, 7);
    assert(g.query(0)[1] == 7);
    assert(g.query(1)[0] == 7);
*/
template<typename T>
class Dijkstra {
private:
    std::vector<std::vector<std::pair<int, T> > > adj;

public:
    explicit Dijkstra(int n) : adj(n) {
    }

    void addEdge(int u, int v, T weight) {
        assert(weight >= 0);
        adj[u].emplace_back(v, weight);
    }

    // O(n + m log(m + 1))，不可达用 T 的最大值表示，有限距离必须小于该值。
    std::vector<T> query(int source) const {
        const T inf = std::numeric_limits<T>::max();
        std::vector<T> dist(adj.size(), inf);
        using State = std::pair<T, int>;
        std::priority_queue<State, std::vector<State>, std::greater<State> > q;
        dist[source] = 0;
        q.emplace(0, source);
        while (!q.empty()) {
            T d = q.top().first;
            int u = q.top().second;
            q.pop();
            if (d != dist[u]) continue;
            for (const auto &edge: adj[u]) {
                int v = edge.first;
                T w = edge.second;
                if (w > inf - d || d + w >= dist[v]) continue;
                dist[v] = d + w;
                q.emplace(dist[v], v);
            }
        }
        return dist;
    }
};

#endif //DIJKSTRA_HPP

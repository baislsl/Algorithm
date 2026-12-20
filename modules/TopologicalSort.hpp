#ifndef TOPOLOGICALSORT_HPP
#define TOPOLOGICALSORT_HPP

#include <bits/stdc++.h>

/*
拓扑排序（Kahn 算法）

用于课程先修关系、任务调度和有向图判环。顶点从 0 开始，边 u -> v
表示必须先处理 u，再处理 v。合法顺序可能有多种，结果不保证字典序最小。

将所有入度为 0 的顶点入队。每取出一个顶点就把它追加到结果，并将其
每条出边终点的入度减一。入度变为 0 表示所有前置条件都已满足。
如果队列耗尽后还有顶点未输出，剩余图中每个顶点都有前驱，必然存在环。
每次 sort 都复制初始入度，允许重复调用。n 个点、m 条边的时间和总空间
均为 O(n + m)，其中排序额外需要 O(n) 空间。

示例 1  课程 0 和 1 均完成后才能选 2，完成 2 后才能选 3
    TopologicalSort courses(4);
    courses.addEdge(0, 2);
    courses.addEdge(1, 2);
    courses.addEdge(2, 3);
    std::vector<int> order;
    bool ok = courses.sort(order);
    assert(ok && order[2] == 2 && order[3] == 3);

示例 2  循环依赖，返回 false 并清空输出
    TopologicalSort tasks(3);
    tasks.addEdge(0, 1);
    tasks.addEdge(1, 2);
    tasks.addEdge(2, 1);
    std::vector<int> order;
    bool ok = tasks.sort(order);
    assert(!ok && order.empty());
*/
class TopologicalSort {
private:
    std::vector<std::vector<int> > adj;
    std::vector<int> indegree;

public:
    explicit TopologicalSort(int n) : adj(n), indegree(n) {
    }

    void addEdge(int u, int v) {
        adj[u].push_back(v);
        ++indegree[v];
    }

    // 有环时返回 false 并清空 order。
    bool sort(std::vector<int> &order) const {
        order.clear();
        std::vector<int> degree = indegree;
        std::queue<int> q;
        for (int i = 0; i < static_cast<int>(degree.size()); ++i) {
            if (degree[i] == 0) q.push(i);
        }
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            order.push_back(u);
            for (int v: adj[u]) {
                if (--degree[v] == 0) q.push(v);
            }
        }
        if (order.size() == adj.size()) return true;
        order.clear();
        return false;
    }
};

#endif //TOPOLOGICALSORT_HPP

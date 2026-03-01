/**
 * 第7章 图 - 邻接表、DFS、BFS、最短路径、最小生成树
 * 大学数据结构与算法
 */
#ifndef GRAPH_HPP
#define GRAPH_HPP

#include <vector>
#include <queue>
#include <algorithm>
#include <limits>
#include <functional>

class Graph {
private:
    size_t n;
    bool directed;
    std::vector<std::vector<std::pair<size_t, int>>> adj;

public:
    Graph(size_t vertices, bool dir = false) : n(vertices), directed(dir) {
        adj.resize(n);
    }

    void addEdge(size_t u, size_t v, int w = 1) {
        adj[u].emplace_back(v, w);
        if (!directed) adj[v].emplace_back(u, w);
    }

    // DFS
    void dfs(size_t start, std::vector<bool>& visited, std::vector<size_t>& result) const {
        std::function<void(size_t)> dfsImpl = [&](size_t u) {
            visited[u] = true;
            result.push_back(u);
            for (const auto& [v, w] : adj[u]) {
                if (!visited[v]) dfsImpl(v);
            }
        };
        dfsImpl(start);
    }

    // BFS
    void bfs(size_t start, std::vector<size_t>& result) const {
        std::vector<bool> visited(n, false);
        std::queue<size_t> q;
        q.push(start);
        visited[start] = true;

        while (!q.empty()) {
            size_t u = q.front();
            q.pop();
            result.push_back(u);
            for (const auto& [v, w] : adj[u]) {
                if (!visited[v]) {
                    visited[v] = true;
                    q.push(v);
                }
            }
        }
    }

    // Dijkstra 单源最短路径
    std::vector<int> dijkstra(size_t source) const {
        std::vector<int> dist(n, std::numeric_limits<int>::max());
        dist[source] = 0;
        std::priority_queue<std::pair<int, size_t>, std::vector<std::pair<int, size_t>>, std::greater<>> pq;
        pq.push({0, source});

        while (!pq.empty()) {
            auto [d, u] = pq.top();
            pq.pop();
            if (d > dist[u]) continue;
            for (const auto& [v, w] : adj[u]) {
                int newDist = dist[u] + w;
                if (newDist < dist[v]) {
                    dist[v] = newDist;
                    pq.push({newDist, v});
                }
            }
        }
        return dist;
    }

    // Prim 最小生成树
    int prim() const {
        std::vector<bool> inMST(n, false);
        std::vector<int> key(n, std::numeric_limits<int>::max());
        key[0] = 0;
        int totalWeight = 0;

        for (size_t count = 0; count < n; ++count) {
            int minKey = std::numeric_limits<int>::max();
            size_t u = 0;
            for (size_t i = 0; i < n; ++i) {
                if (!inMST[i] && key[i] < minKey) {
                    minKey = key[i];
                    u = i;
                }
            }
            inMST[u] = true;
            totalWeight += minKey;

            for (const auto& [v, w] : adj[u]) {
                if (!inMST[v] && w < key[v])
                    key[v] = w;
            }
        }
        return totalWeight;
    }
};

#endif

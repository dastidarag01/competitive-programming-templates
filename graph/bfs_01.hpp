#pragma once
#include <deque>
#include <utility>
#include <vector>

// 0-based 0-1 BFS for edge weights in {0, 1}; returns -1 for unreachable vertices
inline vector<int> bfs01(const vector<vector<pair<int, int>>>& adj, int src) {
    constexpr int INF = 1000000000;
    int n = static_cast<int>(adj.size());
    vector<int> dist(n, INF);
    if (src < 0 || src >= n) {
        dist.assign(n, -1);
        return dist;
    }

    deque<int> dq;
    dist[src] = 0;
    dq.push_front(src);

    while (!dq.empty()) {
        int u = dq.front();
        dq.pop_front();
        for (auto [v, weight] : adj[u]) {
            int cand = dist[u] + weight;
            if (cand < dist[v]) {
                dist[v] = cand;
                if (weight == 0) {
                    dq.push_front(v);
                } else {
                    dq.push_back(v);
                }
            }
        }
    }

    for (int u = 0; u < n; u++) {
        if (dist[u] == INF) {
            dist[u] = -1;
        }
    }
    return dist;
}

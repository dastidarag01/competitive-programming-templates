#pragma once
#include <deque>
#include <utility>
#include <vector>

/*
 * 0-1 BFS for graphs with edge weights strictly in {0, 1} — 0-based [0, n - 1].
 * Complexity: O(V + E).
 * Notes: Unreachable vertices have distance -1.
 * Usage:
 *   vector<vector<pair<int, int>>> adj(n);
 *   adj[u].push_back({v, w});        // w is 0 or 1
 *   vector<int> dist = bfs01(adj, src);
 */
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

#pragma once
#include <functional>
#include <queue>
#include <utility>
#include <vector>

/*
 * Dijkstra's shortest paths for non-negative edge weights — 0-based [0, n - 1].
 * Complexity: O((V + E) log V).
 * Notes: Unreachable vertices have distance INF (4e18). Do NOT use with negative weights.
 * Usage:
 *   vector<vector<pair<int, long long>>> adj(n);
 *   adj[u].push_back({v, w});
 *   vector<long long> dist = dijkstra(adj, src);
 */
inline vector<long long> dijkstra(const vector<vector<pair<int, long long>>>& adj, int src) {
    constexpr long long INF = 4000000000000000000LL;
    int n = static_cast<int>(adj.size());
    vector<long long> dist(n, INF);
    if (src < 0 || src >= n) return dist;

    using State = pair<long long, int>;
    priority_queue<State, vector<State>, greater<State>> pq;
    dist[src] = 0;
    pq.push({0, src});

    while (!pq.empty()) {
        auto [curDist, u] = pq.top();
        pq.pop();
        if (curDist > dist[u]) continue;
        for (auto [v, weight] : adj[u]) {
            if (dist[u] + weight < dist[v]) {
                dist[v] = dist[u] + weight;
                pq.push({dist[v], v});
            }
        }
    }
    return dist;
}

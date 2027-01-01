#pragma once
#include <queue>
#include <vector>

/*
 * Kahn's topological sort (BFS) for directed graphs — 0-based [0, n - 1].
 * Complexity: O(V + E).
 * Notes: Returns an empty vector if the graph contains a cycle.
 * Usage:
 *   vector<int> order = topoSort(adj);
 *   if (order.empty() && !adj.empty()) { // cycle detected }
 */
inline vector<int> topoSort(const vector<vector<int>>& adj) {
    int n = static_cast<int>(adj.size());
    vector<int> indegree(n, 0);
    for (int u = 0; u < n; u++) {
        for (int v : adj[u]) {
            indegree[v]++;
        }
    }

    queue<int> q;
    for (int u = 0; u < n; u++) {
        if (indegree[u] == 0) {
            q.push(u);
        }
    }

    vector<int> order;
    order.reserve(n);
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        order.push_back(u);
        for (int v : adj[u]) {
            indegree[v]--;
            if (indegree[v] == 0) {
                q.push(v);
            }
        }
    }

    if (static_cast<int>(order.size()) != n) return {};
    return order;
}

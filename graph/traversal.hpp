#pragma once
#include <queue>
#include <vector>

/*
 * Depth-First Search — 0-based [0, n - 1].
 * Complexity: O(V + E).
 * Usage:
 *   vector<bool> vis(n, false);
 *   dfs(start, adj, vis);
 */
inline void dfs(int u, const vector<vector<int>>& adj, vector<bool>& visited) {
    visited[u] = true;
    for (int v : adj[u]) {
        if (!visited[v]) {
            dfs(v, adj, visited);
        }
    }
}

/*
 * Breadth-First Search for unweighted shortest paths — 0-based [0, n - 1].
 * Complexity: O(V + E).
 * Notes: Unreachable vertices have distance -1.
 * Usage:
 *   vector<int> dist = bfs(adj, src);
 */
inline vector<int> bfs(const vector<vector<int>>& adj, int start) {
    int n = static_cast<int>(adj.size());
    vector<int> dist(n, -1);
    if (start < 0 || start >= n) return dist;

    queue<int> q;
    dist[start] = 0;
    q.push(start);
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (int v : adj[u]) {
            if (dist[v] == -1) {
                dist[v] = dist[u] + 1;
                q.push(v);
            }
        }
    }
    return dist;
}

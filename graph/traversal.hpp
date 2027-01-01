#pragma once
#include <queue>
#include <vector>

// 0-based Depth-First Search on adjacency list
inline void dfs(int u, const vector<vector<int>>& adj, vector<bool>& visited) {
    visited[u] = true;
    for (int v : adj[u]) {
        if (!visited[v]) {
            dfs(v, adj, visited);
        }
    }
}

// 0-based Breadth-First Search returning shortest edge distances (-1 if unreachable)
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

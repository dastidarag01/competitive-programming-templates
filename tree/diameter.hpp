#pragma once
#include <algorithm>
#include <functional>
#include <vector>

/*
 * Tree diameter (edge count of longest simple path) — 0-based [0, n - 1].
 * Complexity: O(n).
 * Notes: Returns 0 if n <= 1. Assumes adj is a connected undirected tree.
 * Usage:
 *   int diam = treeDiameter(adj);
 */
inline int treeDiameter(const vector<vector<int>>& adj) {
    int n = static_cast<int>(adj.size());
    if (n <= 1) return 0;

    int bestDiameter = 0;
    function<int(int, int)> dfs = [&](int u, int parent) -> int {
        int max1 = 0, max2 = 0;
        for (int v : adj[u]) {
            if (v == parent) continue;
            int childDepth = dfs(v, u) + 1;
            if (childDepth >= max1) {
                max2 = max1;
                max1 = childDepth;
            } else if (childDepth > max2) {
                max2 = childDepth;
            }
        }
        bestDiameter = max(bestDiameter, max1 + max2);
        return max1;
    };

    dfs(0, -1);
    return bestDiameter;
}

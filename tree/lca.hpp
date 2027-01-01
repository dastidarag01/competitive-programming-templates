#pragma once
#include <vector>

// 0-based Lowest Common Ancestor using binary lifting
class LCA {
private:
    int n, maxLog, timer;
    vector<int> tin, tout, depth;
    vector<vector<int>> up;

    void dfs(int u, int parent, const vector<vector<int>>& adj) {
        tin[u] = ++timer;
        up[u][0] = parent;
        for (int k = 1; k < maxLog; k++) {
            up[u][k] = up[up[u][k - 1]][k - 1];
        }
        for (int v : adj[u]) {
            if (v != parent) {
                depth[v] = depth[u] + 1;
                dfs(v, u, adj);
            }
        }
        tout[u] = ++timer;
    }

public:
    explicit LCA(const vector<vector<int>>& adj, int root = 0)
        : n(static_cast<int>(adj.size())), maxLog(1), timer(0) {
        if (n == 0) return;
        while ((1 << maxLog) <= n) {
            maxLog++;
        }
        tin.assign(n, 0);
        tout.assign(n, 0);
        depth.assign(n, 0);
        up.assign(n, vector<int>(maxLog, root));
        dfs(root, root, adj);
    }

    bool isAncestor(int u, int v) const {
        return tin[u] <= tin[v] && tout[u] >= tout[v];
    }

    int lca(int u, int v) const {
        if (isAncestor(u, v)) return u;
        if (isAncestor(v, u)) return v;
        for (int k = maxLog - 1; k >= 0; k--) {
            if (!isAncestor(up[u][k], v)) {
                u = up[u][k];
            }
        }
        return up[u][0];
    }

    int dist(int u, int v) const {
        int ancestor = lca(u, v);
        return depth[u] + depth[v] - 2 * depth[ancestor];
    }

    // Returns k-th ancestor of u, or -1 if k < 0 or k > depth[u]
    int kthAncestor(int u, int k) const {
        if (k < 0 || k > depth[u]) return -1;
        for (int bit = 0; bit < maxLog; bit++) {
            if ((k >> bit) & 1) {
                u = up[u][bit];
            }
        }
        return u;
    }

    int getDepth(int u) const {
        return depth[u];
    }
};

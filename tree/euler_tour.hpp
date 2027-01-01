#pragma once
#include <vector>

/*
 * Euler Tour subtree flattening — 0-based [0, n - 1].
 * Complexity: O(n) build, O(1) queries.
 * Notes: Subtree of u maps to inclusive range [entry(u), exit(u)] for FenwickTree / SegTree.
 * Usage:
 *   EulerTour tour(adj);             // or EulerTour tour(adj, root);
 *   FenwickTree ft(n);
 *   for (int u = 0; u < n; u++) ft.update(tour.entry(u), val[u]);
 *   long long subSum = ft.rangeQuery(tour.entry(u), tour.exit(u));
 */
class EulerTour {
private:
    int n, timer;
    vector<int> tin, tout, order;

    void dfs(int u, int parent, const vector<vector<int>>& adj) {
        tin[u] = timer++;
        order.push_back(u);
        for (int v : adj[u]) {
            if (v != parent) {
                dfs(v, u, adj);
            }
        }
        tout[u] = timer - 1;
    }

public:
    explicit EulerTour(const vector<vector<int>>& adj, int root = 0)
        : n(static_cast<int>(adj.size())), timer(0), tin(n, 0), tout(n, 0) {
        if (n == 0) return;
        order.reserve(n);
        dfs(root, -1, adj);
    }

    int entry(int u) const {
        return tin[u];
    }

    int exit(int u) const {
        return tout[u];
    }

    int subtreeSize(int u) const {
        return tout[u] - tin[u] + 1;
    }

    bool isAncestor(int u, int v) const {
        return tin[u] <= tin[v] && tout[v] <= tout[u];
    }

    const vector<int>& flatOrder() const {
        return order;
    }
};

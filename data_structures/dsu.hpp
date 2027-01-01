#pragma once
#include <numeric>
#include <utility>
#include <vector>

/*
 * Disjoint Set Union (Union-Find) — 0-based [0, n - 1], path compression + union by size.
 * Complexity: O(n) space, amortized O(alpha(n)) per operation.
 * Notes: merge(u, v) returns true only if u and v were in different components.
 * Usage:
 *   DSU dsu(n);
 *   if (dsu.merge(u, v)) mstEdges++;
 *   bool connected = dsu.same(u, v);
 *   int sz = dsu.size(u), comps = dsu.componentCount();
 */
class DSU {
private:
    int components;
    vector<int> parent, compSize;

public:
    explicit DSU(int size) : components(size), parent(size), compSize(size, 1) {
        iota(parent.begin(), parent.end(), 0);
    }

    int find(int u) {
        if (parent[u] != u) {
            parent[u] = find(parent[u]);
        }
        return parent[u];
    }

    bool same(int u, int v) {
        return find(u) == find(v);
    }

    int size(int u) {
        return compSize[find(u)];
    }

    int componentCount() const {
        return components;
    }

    bool merge(int u, int v) {
        int rootU = find(u), rootV = find(v);
        if (rootU == rootV) return false;
        if (compSize[rootU] < compSize[rootV]) swap(rootU, rootV);
        parent[rootV] = rootU;
        compSize[rootU] += compSize[rootV];
        components--;
        return true;
    }
};

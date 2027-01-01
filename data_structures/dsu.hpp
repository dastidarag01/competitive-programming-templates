#pragma once
#include <numeric>
#include <utility>
#include <vector>

// 0-based Disjoint Set Union with path compression and union by size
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

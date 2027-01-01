#pragma once
#include <algorithm>
#include <vector>
#include "data_structures/dsu.hpp"

struct WeightedEdge {
    int u, v;
    long long weight;
};

struct MSTResult {
    long long totalWeight;
    vector<WeightedEdge> edges;
    bool isConnected;
};

// 0-based Kruskal's Minimum Spanning Tree / Forest using DSU
inline MSTResult kruskalMST(int n, vector<WeightedEdge> edges) {
    sort(edges.begin(), edges.end(), [](const WeightedEdge& a, const WeightedEdge& b) {
        return a.weight < b.weight;
    });

    DSU dsu(n);
    long long totalWeight = 0;
    vector<WeightedEdge> chosen;
    for (const WeightedEdge& edge : edges) {
        if (dsu.merge(edge.u, edge.v)) {
            totalWeight += edge.weight;
            chosen.push_back(edge);
        }
    }

    bool connected = (n <= 1 || dsu.componentCount() == 1);
    return {totalWeight, chosen, connected};
}

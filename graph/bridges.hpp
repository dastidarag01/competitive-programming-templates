#pragma once
#include <algorithm>
#include <utility>
#include <vector>

/*
 * Tarjan's bridges and articulation points for undirected graphs — 0-based [0, n - 1].
 * Complexity: O(V + E).
 * Notes:
 *   - Add both u->v and v->u to adj. Safe on disconnected graphs, self-loops, multi-edges.
 *   - Bridges are sorted pairs {min(u, v), max(u, v)}; articulation points are sorted unique.
 * Usage:
 *   BridgesAndArticulation ba(adj);
 *   auto bridges = ba.getBridges();
 *   auto artPts = ba.getArticulationPoints();
 *   bool cut = ba.isArticulationPoint(u);
 */
class BridgesAndArticulation {
private:
    int n, timer;
    vector<int> disc, low;
    vector<bool> isArtic;
    vector<pair<int, int>> bridges;
    vector<int> articulationPoints;
    vector<vector<int>> graph;

    void dfs(int u, int parent) {
        disc[u] = low[u] = ++timer;
        int children = 0;
        bool skippedParent = false;

        for (int v : graph[u]) {
            if (v == u) continue; // ignore self-loops
            if (v == parent && !skippedParent) {
                skippedParent = true;
                continue;
            }
            if (disc[v] != 0) {
                low[u] = min(low[u], disc[v]);
            } else {
                children++;
                dfs(v, u);
                low[u] = min(low[u], low[v]);
                if (low[v] > disc[u]) {
                    bridges.push_back({min(u, v), max(u, v)});
                }
                if (parent != -1 && low[v] >= disc[u]) {
                    isArtic[u] = true;
                }
            }
        }

        if (parent == -1 && children > 1) {
            isArtic[u] = true;
        }
    }

public:
    explicit BridgesAndArticulation(const vector<vector<int>>& adj)
        : n(static_cast<int>(adj.size())),
          timer(0),
          disc(n, 0),
          low(n, 0),
          isArtic(n, false),
          graph(adj) {
        for (int u = 0; u < n; u++) {
            if (disc[u] == 0) {
                dfs(u, -1);
            }
        }
        sort(bridges.begin(), bridges.end());
        for (int u = 0; u < n; u++) {
            if (isArtic[u]) {
                articulationPoints.push_back(u);
            }
        }
    }

    const vector<pair<int, int>>& getBridges() const {
        return bridges;
    }

    const vector<int>& getArticulationPoints() const {
        return articulationPoints;
    }

    bool isArticulationPoint(int u) const {
        return isArtic[u];
    }
};

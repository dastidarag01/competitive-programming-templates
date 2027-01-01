#pragma once
#include <algorithm>
#include <stack>
#include <utility>
#include <vector>

/*
 * Tarjan's Strongly Connected Components for directed graphs — 0-based [0, n - 1].
 * Complexity: O(V + E).
 * Notes: Handles disconnected graphs. Component IDs are in topological order (compId[u] <= compId[v]).
 * Usage:
 *   TarjanSCC scc(adj);
 *   int c = scc.compId(u);
 *   int total = scc.componentCount();
 *   auto dag = scc.condensationGraph();   // deduplicated DAG over [0, total - 1]
 */
class TarjanSCC {
private:
    int n, timer, compCount;
    vector<int> disc, low, comp;
    vector<bool> onStack;
    stack<int> st;
    vector<vector<int>> components;
    vector<vector<int>> graph;

    void dfs(int u) {
        disc[u] = low[u] = ++timer;
        st.push(u);
        onStack[u] = true;

        for (int v : graph[u]) {
            if (disc[v] == 0) {
                dfs(v);
                low[u] = min(low[u], low[v]);
            } else if (onStack[v]) {
                low[u] = min(low[u], disc[v]);
            }
        }

        if (low[u] == disc[u]) {
            vector<int> scc;
            while (true) {
                int v = st.top();
                st.pop();
                onStack[v] = false;
                comp[v] = compCount;
                scc.push_back(v);
                if (v == u) break;
            }
            components.push_back(std::move(scc));
            compCount++;
        }
    }

public:
    explicit TarjanSCC(const vector<vector<int>>& adj)
        : n(static_cast<int>(adj.size())),
          timer(0),
          compCount(0),
          disc(n, 0),
          low(n, 0),
          comp(n, -1),
          onStack(n, false),
          graph(adj) {
        for (int u = 0; u < n; u++) {
            if (disc[u] == 0) {
                dfs(u);
            }
        }
        // Reverse so SCC indices follow topological order
        reverse(components.begin(), components.end());
        for (int id = 0; id < compCount; id++) {
            for (int u : components[id]) {
                comp[u] = id;
            }
        }
    }

    int componentCount() const {
        return compCount;
    }

    const vector<int>& compIds() const {
        return comp;
    }

    int compId(int u) const {
        return comp[u];
    }

    const vector<vector<int>>& sccs() const {
        return components;
    }

    // Builds deduplicated condensation DAG over SCC indices [0, compCount - 1]
    vector<vector<int>> condensationGraph() const {
        vector<vector<int>> dag(compCount);
        for (int u = 0; u < n; u++) {
            for (int v : graph[u]) {
                if (comp[u] != comp[v]) {
                    dag[comp[u]].push_back(comp[v]);
                }
            }
        }
        for (int id = 0; id < compCount; id++) {
            sort(dag[id].begin(), dag[id].end());
            dag[id].erase(unique(dag[id].begin(), dag[id].end()), dag[id].end());
        }
        return dag;
    }
};

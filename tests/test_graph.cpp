#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <string>
#include <vector>

using namespace std;

#include "graph/dijkstra.hpp"
#include "graph/grid_bfs.hpp"
#include "graph/tarjan_scc.hpp"
#include "graph/traversal.hpp"

void testTraversal() {
    vector<vector<int>> adj(6);
    auto addEdge = [&](int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    };
    addEdge(0, 1);
    addEdge(1, 2);
    addEdge(0, 3);
    addEdge(4, 5);

    vector<bool> vis(6, false);
    dfs(0, adj, vis);
    assert(vis[0] && vis[1] && vis[2] && vis[3]);
    assert(!vis[4] && !vis[5]);

    vector<int> dist = bfs(adj, 0);
    assert(dist == (vector<int>{0, 1, 2, 1, -1, -1}));
    cout << "[PASS] Traversal (DFS/BFS)\n";
}

void testDijkstra() {
    mt19937 rng(101);
    constexpr long long INF = 4000000000000000000LL;

    for (int trial = 0; trial < 25; trial++) {
        int n = 1 + static_cast<int>(rng() % 20);
        int m = static_cast<int>(rng() % (n * n + 1));
        vector<vector<pair<int, long long>>> adj(n);
        vector<vector<long long>> fw(n, vector<long long>(n, INF));
        for (int i = 0; i < n; i++) fw[i][i] = 0;

        for (int e = 0; e < m; e++) {
            int u = static_cast<int>(rng() % n);
            int v = static_cast<int>(rng() % n);
            long long w = static_cast<long long>(rng() % 50);
            adj[u].push_back({v, w});
            fw[u][v] = min(fw[u][v], w);
        }

        for (int k = 0; k < n; k++) {
            for (int i = 0; i < n; i++) {
                for (int j = 0; j < n; j++) {
                    if (fw[i][k] < INF && fw[k][j] < INF) {
                        fw[i][j] = min(fw[i][j], fw[i][k] + fw[k][j]);
                    }
                }
            }
        }

        for (int src = 0; src < n; src++) {
            vector<long long> dist = dijkstra(adj, src);
            assert(dist == fw[src]);
        }
    }
    cout << "[PASS] Dijkstra\n";
}

void testGridBfs() {
    vector<string> grid = {
        ".#...",
        ".#.#.",
        "...#.",
        "####.",
        "....."
    };
    auto dist = gridBfs(grid, 0, 0);
    assert(dist[0][0] == 0);
    assert(dist[2][0] == 2);
    assert(dist[2][2] == 4);
    assert(dist[0][2] == 6);
    assert(dist[4][0] == 16);
    assert(dist[0][1] == -1);
    assert(dist[3][1] == -1);

    // Blocked start returns all -1
    auto blockedStart = gridBfs(grid, 0, 1);
    assert(blockedStart[0][0] == -1 && blockedStart[0][1] == -1);

    // Empty grid overload (Manhattan distance)
    auto emptyDist = gridBfs(5, 7, 2, 3);
    for (int r = 0; r < 5; r++) {
        for (int c = 0; c < 7; c++) {
            assert(emptyDist[r][c] == abs(r - 2) + abs(c - 3));
        }
    }
    cout << "[PASS] GridBFS\n";
}

void testTarjanSCC() {
    mt19937 rng(202);
    for (int trial = 0; trial < 30; trial++) {
        int n = 1 + static_cast<int>(rng() % 20);
        int m = static_cast<int>(rng() % (n * 3 + 1));
        vector<vector<int>> adj(n);
        vector<vector<bool>> reach(n, vector<bool>(n, false));
        for (int i = 0; i < n; i++) reach[i][i] = true;

        for (int e = 0; e < m; e++) {
            int u = static_cast<int>(rng() % n);
            int v = static_cast<int>(rng() % n); // includes self-loops
            adj[u].push_back(v);
            reach[u][v] = true;
        }

        // Transitive closure via Floyd-Warshall
        for (int k = 0; k < n; k++) {
            for (int i = 0; i < n; i++) {
                if (!reach[i][k]) continue;
                for (int j = 0; j < n; j++) {
                    if (reach[k][j]) reach[i][j] = true;
                }
            }
        }

        TarjanSCC tarjan(adj);

        // Check SCC equivalence matches mutual reachability
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                bool mutual = reach[i][j] && reach[j][i];
                assert((tarjan.compId(i) == tarjan.compId(j)) == mutual);
            }
        }

        // Verify partition completeness
        int seen = 0;
        for (int id = 0; id < tarjan.componentCount(); id++) {
            for (int u : tarjan.sccs()[id]) {
                assert(tarjan.compId(u) == id);
                seen++;
            }
        }
        assert(seen == n);

        // Verify topological order and DAG property on condensation graph
        auto dag = tarjan.condensationGraph();
        assert(static_cast<int>(dag.size()) == tarjan.componentCount());
        for (int u = 0; u < tarjan.componentCount(); u++) {
            for (int v : dag[u]) {
                assert(u < v);
            }
        }
    }
    cout << "[PASS] TarjanSCC\n";
}

int main() {
    testTraversal();
    testDijkstra();
    testGridBfs();
    testTarjanSCC();
    return 0;
}

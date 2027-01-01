#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <string>
#include <vector>

using namespace std;

#include "graph/bfs_01.hpp"
#include "graph/bridges.hpp"
#include "graph/dijkstra.hpp"
#include "graph/grid_bfs.hpp"
#include "graph/kruskal.hpp"
#include "graph/tarjan_scc.hpp"
#include "graph/topo_sort.hpp"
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

void testTopoSort() {
    // Empty graph
    assert(topoSort({}).empty());

    // Disconnected DAG
    vector<vector<int>> dag(6);
    dag[5].push_back(2);
    dag[5].push_back(0);
    dag[4].push_back(0);
    dag[4].push_back(1);
    dag[2].push_back(3);
    dag[3].push_back(1);
    vector<int> order = topoSort(dag);
    assert(static_cast<int>(order.size()) == 6);
    vector<int> pos(6);
    for (int i = 0; i < 6; i++) pos[order[i]] = i;
    for (int u = 0; u < 6; u++) {
        for (int v : dag[u]) assert(pos[u] < pos[v]);
    }

    // Graph with cycle returns empty
    vector<vector<int>> cyclic(3);
    cyclic[0].push_back(1);
    cyclic[1].push_back(2);
    cyclic[2].push_back(0);
    assert(topoSort(cyclic).empty());

    cout << "[PASS] topoSort\n";
}

void testKruskalMST() {
    mt19937 rng(601);
    uniform_int_distribution<long long> weightDist(-50, 50);

    // Single vertex edge case
    MSTResult single = kruskalMST(1, {});
    assert(single.isConnected && single.totalWeight == 0 && single.edges.empty());

    for (int trial = 0; trial < 30; trial++) {
        int n = 2 + static_cast<int>(rng() % 18);
        int m = static_cast<int>(rng() % (n * 3 + 1));
        vector<WeightedEdge> edges;
        vector<vector<pair<int, long long>>> adj(n);
        for (int i = 0; i < m; i++) {
            int u = static_cast<int>(rng() % n);
            int v = static_cast<int>(rng() % n);
            long long w = weightDist(rng);
            edges.push_back({u, v, w});
            if (u != v) {
                adj[u].push_back({v, w});
                adj[v].push_back({u, w});
            }
        }

        MSTResult res = kruskalMST(n, edges);

        // Compare against O(n^2) Prim's MSF
        constexpr long long INF = 4000000000000000000LL;
        vector<bool> used(n, false);
        long long primWeight = 0;
        int comps = 0;
        for (int start = 0; start < n; start++) {
            if (used[start]) continue;
            comps++;
            vector<long long> key(n, INF);
            key[start] = 0;
            for (int iter = 0; iter < n; iter++) {
                int bestU = -1;
                for (int u = 0; u < n; u++) {
                    if (!used[u] && key[u] < INF && (bestU == -1 || key[u] < key[bestU])) {
                        bestU = u;
                    }
                }
                if (bestU == -1) break;
                used[bestU] = true;
                primWeight += key[bestU];
                for (auto [v, w] : adj[bestU]) {
                    if (!used[v] && w < key[v]) {
                        key[v] = w;
                    }
                }
            }
        }

        assert(res.totalWeight == primWeight);
        assert(res.isConnected == (comps == 1));
        assert(static_cast<int>(res.edges.size()) == n - comps);
    }
    cout << "[PASS] kruskalMST\n";
}

void testBridgesAndArticulation() {
    auto countComponents = [](int n, const vector<pair<int, int>>& edges, int skipEdge, int skipVertex) {
        vector<vector<int>> adj(n);
        for (int i = 0; i < static_cast<int>(edges.size()); i++) {
            if (i == skipEdge) continue;
            auto [u, v] = edges[i];
            if (u == skipVertex || v == skipVertex) continue;
            adj[u].push_back(v);
            adj[v].push_back(u);
        }
        vector<bool> vis(n, false);
        int comps = 0;
        for (int u = 0; u < n; u++) {
            if (u == skipVertex || vis[u]) continue;
            comps++;
            dfs(u, adj, vis);
        }
        return comps;
    };

    mt19937 rng(702);
    for (int trial = 0; trial < 30; trial++) {
        int n = 1 + static_cast<int>(rng() % 14);
        int m = static_cast<int>(rng() % (n * 2 + 5));
        vector<pair<int, int>> edges;
        vector<vector<int>> adj(n);
        for (int i = 0; i < m; i++) {
            int u = static_cast<int>(rng() % n);
            int v = static_cast<int>(rng() % n); // includes self-loops and parallel edges
            edges.push_back({u, v});
            adj[u].push_back(v);
            adj[v].push_back(u);
        }

        BridgesAndArticulation tarjan(adj);
        int baseComps = countComponents(n, edges, -1, -1);

        vector<pair<int, int>> expectedBridges;
        for (int i = 0; i < m; i++) {
            auto [u, v] = edges[i];
            if (u == v) continue;
            if (countComponents(n, edges, i, -1) > baseComps) {
                expectedBridges.push_back({min(u, v), max(u, v)});
            }
        }
        sort(expectedBridges.begin(), expectedBridges.end());
        assert(tarjan.getBridges() == expectedBridges);

        vector<int> expectedArtic;
        for (int u = 0; u < n; u++) {
            bool isArt = (countComponents(n, edges, -1, u) > baseComps);
            assert(tarjan.isArticulationPoint(u) == isArt);
            if (isArt) expectedArtic.push_back(u);
        }
        assert(tarjan.getArticulationPoints() == expectedArtic);
    }
    cout << "[PASS] BridgesAndArticulation\n";
}

void testBfs01() {
    mt19937 rng(803);
    constexpr long long INF = 4000000000000000000LL;

    for (int trial = 0; trial < 30; trial++) {
        int n = 1 + static_cast<int>(rng() % 25);
        int m = static_cast<int>(rng() % (n * 4 + 1));
        vector<vector<pair<int, int>>> adj01(n);
        vector<vector<pair<int, long long>>> adjW(n);

        for (int i = 0; i < m; i++) {
            int u = static_cast<int>(rng() % n);
            int v = static_cast<int>(rng() % n);
            int w = static_cast<int>(rng() % 2);
            adj01[u].push_back({v, w});
            adjW[u].push_back({v, w});
        }

        for (int src = 0; src < n; src++) {
            vector<int> got = bfs01(adj01, src);
            vector<long long> expected = dijkstra(adjW, src);
            for (int u = 0; u < n; u++) {
                int expVal = (expected[u] >= INF) ? -1 : static_cast<int>(expected[u]);
                assert(got[u] == expVal);
            }
        }
    }
    cout << "[PASS] bfs01\n";
}

int main() {
    testTraversal();
    testDijkstra();
    testGridBfs();
    testTarjanSCC();
    testTopoSort();
    testKruskalMST();
    testBridgesAndArticulation();
    testBfs01();
    return 0;
}

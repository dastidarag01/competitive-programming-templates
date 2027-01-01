#include <algorithm>
#include <cassert>
#include <iostream>
#include <queue>
#include <random>
#include <vector>

using namespace std;

#include "data_structures/fenwick_tree.hpp"
#include "tree/diameter.hpp"
#include "tree/euler_tour.hpp"
#include "tree/lca.hpp"

void buildParentDepth(
    int u,
    int p,
    int d,
    const vector<vector<int>>& adj,
    vector<int>& parent,
    vector<int>& depth
) {
    parent[u] = p;
    depth[u] = d;
    for (int v : adj[u]) {
        if (v != p) buildParentDepth(v, u, d + 1, adj, parent, depth);
    }
}

void testLCA() {
    mt19937 rng(303);

    // Single node tree
    vector<vector<int>> one(1);
    LCA lcaOne(one, 0);
    assert(lcaOne.lca(0, 0) == 0);
    assert(lcaOne.dist(0, 0) == 0);
    assert(lcaOne.kthAncestor(0, 0) == 0);
    assert(lcaOne.kthAncestor(0, 1) == -1);
    assert(lcaOne.kthAncestor(0, -1) == -1);

    for (int trial = 0; trial < 25; trial++) {
        int n = 1 + static_cast<int>(rng() % 40);
        vector<vector<int>> adj(n);
        for (int u = 1; u < n; u++) {
            int p = static_cast<int>(rng() % u);
            adj[u].push_back(p);
            adj[p].push_back(u);
        }

        int root = (trial % 2 == 0) ? 0 : static_cast<int>(rng() % n);
        LCA lca(adj, root);

        vector<int> parent(n, -1), depth(n, 0);
        buildParentDepth(root, -1, 0, adj, parent, depth);

        auto bruteKth = [&](int u, int k) {
            if (k < 0) return -1;
            while (u != -1 && k > 0) {
                u = parent[u];
                k--;
            }
            return u;
        };

        auto bruteLca = [&](int u, int v) {
            while (depth[u] > depth[v]) u = parent[u];
            while (depth[v] > depth[u]) v = parent[v];
            while (u != v) {
                u = parent[u];
                v = parent[v];
            }
            return u;
        };

        for (int u = 0; u < n; u++) {
            assert(lca.getDepth(u) == depth[u]);
            assert(lca.kthAncestor(u, 0) == u);
            assert(lca.kthAncestor(u, depth[u]) == root);
            assert(lca.kthAncestor(u, depth[u] + 1) == -1);
            assert(lca.kthAncestor(u, 1000000000) == -1);
            assert(lca.kthAncestor(u, -1) == -1);
            for (int k = 0; k <= depth[u]; k++) {
                assert(lca.kthAncestor(u, k) == bruteKth(u, k));
            }
            for (int v = 0; v < n; v++) {
                int expected = bruteLca(u, v);
                assert(lca.lca(u, v) == expected);
                assert(lca.dist(u, v) == depth[u] + depth[v] - 2 * depth[expected]);
                assert(lca.isAncestor(u, v) == (expected == u));
            }
        }
    }
    cout << "[PASS] LCA\n";
}

void testTreeDiameter() {
    mt19937 rng(404);

    assert(treeDiameter({}) == 0);
    assert(treeDiameter(vector<vector<int>>(1)) == 0);
    assert(treeDiameter(vector<vector<int>>{{1}, {0}}) == 1);

    for (int trial = 0; trial < 30; trial++) {
        int n = 2 + static_cast<int>(rng() % 40);
        vector<vector<int>> adj(n);
        for (int u = 1; u < n; u++) {
            int p = static_cast<int>(rng() % u);
            adj[u].push_back(p);
            adj[p].push_back(u);
        }

        int expected = 0;
        for (int src = 0; src < n; src++) {
            vector<int> dist(n, -1);
            queue<int> q;
            dist[src] = 0;
            q.push(src);
            while (!q.empty()) {
                int u = q.front();
                q.pop();
                expected = max(expected, dist[u]);
                for (int v : adj[u]) {
                    if (dist[v] == -1) {
                        dist[v] = dist[u] + 1;
                        q.push(v);
                    }
                }
            }
        }

        assert(treeDiameter(adj) == expected);
    }
    cout << "[PASS] treeDiameter\n";
}

void testEulerTour() {
    mt19937 rng(904);

    // Single node edge case
    EulerTour single(vector<vector<int>>(1), 0);
    assert(single.entry(0) == 0 && single.exit(0) == 0);
    assert(single.subtreeSize(0) == 1);
    assert(single.isAncestor(0, 0));
    assert(single.flatOrder() == (vector<int>{0}));

    for (int trial = 0; trial < 20; trial++) {
        int n = 2 + static_cast<int>(rng() % 35);
        vector<vector<int>> adj(n);
        for (int u = 1; u < n; u++) {
            int p = static_cast<int>(rng() % u);
            adj[u].push_back(p);
            adj[p].push_back(u);
        }

        int root = (trial % 2 == 0) ? 0 : static_cast<int>(rng() % n);
        EulerTour tour(adj, root);
        vector<int> parent(n, -1), depth(n, 0);
        buildParentDepth(root, -1, 0, adj, parent, depth);

        // Verify flatOrder consistency
        assert(static_cast<int>(tour.flatOrder().size()) == n);
        for (int u = 0; u < n; u++) {
            assert(tour.flatOrder()[tour.entry(u)] == u);
        }

        // Verify isAncestor and subtreeSize against parent walk
        for (int u = 0; u < n; u++) {
            int expectedSize = 0;
            for (int v = 0; v < n; v++) {
                int cur = v;
                while (cur != -1 && cur != u) cur = parent[cur];
                bool anc = (cur == u);
                assert(tour.isAncestor(u, v) == anc);
                if (anc) expectedSize++;
            }
            assert(tour.subtreeSize(u) == expectedSize);
        }

        // Integration test: EulerTour + FenwickTree for subtree sum queries
        vector<long long> vals(n);
        FenwickTree ft(n);
        for (int u = 0; u < n; u++) {
            vals[u] = static_cast<long long>(rng() % 100) - 50;
            ft.update(tour.entry(u), vals[u]);
        }
        for (int step = 0; step < 50; step++) {
            int u = static_cast<int>(rng() % n);
            if (step % 2 == 0) {
                long long delta = static_cast<long long>(rng() % 20) - 10;
                vals[u] += delta;
                ft.update(tour.entry(u), delta);
            } else {
                long long expectedSum = 0;
                for (int v = 0; v < n; v++) {
                    if (tour.isAncestor(u, v)) expectedSum += vals[v];
                }
                assert(ft.rangeQuery(tour.entry(u), tour.exit(u)) == expectedSum);
            }
        }
    }
    cout << "[PASS] EulerTour (+ FenwickTree integration)\n";
}

int main() {
    testLCA();
    testTreeDiameter();
    testEulerTour();
    return 0;
}

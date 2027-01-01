#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <set>
#include <vector>

using namespace std;

#include "data_structures/binary_trie.hpp"
#include "data_structures/dsu.hpp"
#include "data_structures/fenwick_tree.hpp"
#include "data_structures/sparse_table.hpp"

void testDSU() {
    mt19937 rng(42);
    const int n = 30;
    DSU dsu(n);
    vector<int> color(n);
    for (int i = 0; i < n; i++) color[i] = i;

    assert(dsu.componentCount() == n);
    int expectedComps = n;

    for (int step = 0; step < 200; step++) {
        int u = static_cast<int>(rng() % n);
        int v = static_cast<int>(rng() % n);
        bool sameExpected = (color[u] == color[v]);
        assert(dsu.same(u, v) == sameExpected);

        bool merged = dsu.merge(u, v);
        assert(merged == !sameExpected);
        if (merged) {
            int oldColor = color[v];
            int newColor = color[u];
            for (int i = 0; i < n; i++) {
                if (color[i] == oldColor) color[i] = newColor;
            }
            expectedComps--;
        }

        assert(dsu.componentCount() == expectedComps);
        int targetSize = 0;
        for (int i = 0; i < n; i++) {
            if (color[i] == color[u]) targetSize++;
        }
        assert(dsu.size(u) == targetSize);
    }
    cout << "[PASS] DSU\n";
}

void testFenwickTree() {
    mt19937 rng(123);
    const int n = 40;
    vector<long long> arr(n);
    for (int i = 0; i < n; i++) arr[i] = static_cast<long long>(rng() % 20);

    FenwickTree ft(arr);
    FenwickTree ftManual(n);
    for (int i = 0; i < n; i++) ftManual.update(i, arr[i]);

    for (int step = 0; step < 300; step++) {
        int op = static_cast<int>(rng() % 3);
        if (op == 0) {
            int idx = static_cast<int>(rng() % n);
            long long delta = static_cast<long long>(rng() % 10);
            arr[idx] += delta;
            ft.update(idx, delta);
            ftManual.update(idx, delta);
        } else if (op == 1) {
            int l = static_cast<int>(rng() % n);
            int r = static_cast<int>(rng() % n);
            if (l > r) swap(l, r);
            long long expected = 0;
            for (int i = l; i <= r; i++) expected += arr[i];
            assert(ft.rangeQuery(l, r) == expected);
            assert(ftManual.rangeQuery(l, r) == expected);
        } else {
            long long total = 0;
            for (long long val : arr) total += val;
            assert(ft.kth(0) == 0);
            assert(ft.kth(-5) == 0);
            assert(ft.kth(total + 1) == n);
            long long k = static_cast<long long>(rng() % (total + 3));
            int expected = n;
            if (k <= 0) {
                expected = 0;
            } else {
                long long pref = 0;
                for (int i = 0; i < n; i++) {
                    pref += arr[i];
                    if (pref >= k) {
                        expected = i;
                        break;
                    }
                }
            }
            assert(ft.kth(k) == expected);
            assert(ftManual.kth(k) == expected);
        }
    }

    assert(ft.prefixQuery(-1) == 0);
    assert(ft.rangeQuery(5, 3) == 0);

    // Zero-element array edge case
    vector<long long> zeros(10, 0);
    FenwickTree ftZero(zeros);
    assert(ftZero.kth(0) == 0);
    assert(ftZero.kth(1) == 10);

    cout << "[PASS] FenwickTree\n";
}

void testSparseTable() {
    mt19937 rng(777);
    uniform_int_distribution<long long> valDist(-1000000LL, 1000000LL);

    // Single element edge case
    SparseTable single({42});
    assert(single.queryIdempotent(0, 0) == 42);
    assert(single.queryAssociative(0, 0) == 42);

    // Empty table safety check
    SparseTable empty(vector<long long>{});
    (void)empty;

    for (int trial = 0; trial < 20; trial++) {
        int n = 1 + static_cast<int>(rng() % 60);
        vector<long long> arr(n);
        for (int i = 0; i < n; i++) arr[i] = valDist(rng);
        SparseTable st(arr);

        for (int l = 0; l < n; l++) {
            long long best = arr[l];
            for (int r = l; r < n; r++) {
                best = min(best, arr[r]);
                assert(st.queryIdempotent(l, r) == best);
                assert(st.queryAssociative(l, r) == best);
            }
        }
    }
    cout << "[PASS] SparseTable\n";
}

void testBinaryTrie() {
    mt19937 rng(999);
    const int bits = 10;
    const int maxVal = (1 << bits) - 1;
    BinaryTrie trie(bits);
    multiset<long long> ms;

    // Empty trie checks
    assert(trie.size() == 0);
    assert(trie.maxXor(123) == -1);
    assert(trie.minXor(123) == -1);
    assert(trie.count(0) == 0);
    assert(!trie.erase(0));
    assert(trie.countXorGreater(5, 0) == 0);

    for (int step = 0; step < 600; step++) {
        int op = static_cast<int>(rng() % 5);
        long long x = static_cast<long long>(rng() % (maxVal + 1));
        if (op == 0 || op == 1) {
            trie.insert(x);
            ms.insert(x);
        } else if (op == 2) {
            auto it = ms.find(x);
            bool expectedErased = (it != ms.end());
            assert(trie.erase(x) == expectedErased);
            if (expectedErased) ms.erase(it);
        } else if (op == 3) {
            long long k = static_cast<long long>(rng() % (maxVal + 20)) - 5;
            int expected = 0;
            for (long long y : ms) {
                if ((x ^ y) > k) expected++;
            }
            assert(trie.countXorGreater(x, k) == expected);
        } else {
            if (ms.empty()) {
                assert(trie.maxXor(x) == -1);
                assert(trie.minXor(x) == -1);
            } else {
                long long bestMax = 0;
                long long bestMin = maxVal + 1;
                for (long long y : ms) {
                    bestMax = max(bestMax, x ^ y);
                    bestMin = min(bestMin, x ^ y);
                }
                assert(trie.maxXor(x) == bestMax);
                assert(trie.minXor(x) == bestMin);
            }
        }
        assert(trie.size() == static_cast<int>(ms.size()));
        assert(trie.count(x) == static_cast<int>(ms.count(x)));
    }
    cout << "[PASS] BinaryTrie\n";
}

int main() {
    testDSU();
    testFenwickTree();
    testSparseTable();
    testBinaryTrie();
    return 0;
}

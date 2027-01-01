#pragma once
#include <algorithm>
#include <vector>

/*
 * Lazy Segment Tree: range add and range minimum query — 0-based [0, n - 1], inclusive [l, r].
 * Complexity: O(n) build, O(log n) update & query.
 * Notes: Returns INF (4e18) if l > r or tree is empty.
 * Usage:
 *   LazySegTreeMin st(arr);
 *   st.update(l, r, delta);
 *   long long mn = st.query(l, r);
 */
class LazySegTreeMin {
public:
    static constexpr long long INF = 4000000000000000000LL;

private:
    int n;
    vector<long long> tree, lazy;

    void build(int node, int l, int r, const vector<long long>& arr) {
        if (l == r) {
            tree[node] = arr[l];
            return;
        }
        int mid = l + (r - l) / 2;
        build(2 * node + 1, l, mid, arr);
        build(2 * node + 2, mid + 1, r, arr);
        tree[node] = min(tree[2 * node + 1], tree[2 * node + 2]);
    }

    void apply(int node, long long val) {
        tree[node] += val;
        lazy[node] += val;
    }

    void push(int node, int l, int r) {
        if (l == r || lazy[node] == 0) return;
        apply(2 * node + 1, lazy[node]);
        apply(2 * node + 2, lazy[node]);
        lazy[node] = 0;
    }

    void update(int node, int l, int r, int ql, int qr, long long val) {
        if (qr < l || r < ql) return;
        if (ql <= l && r <= qr) {
            apply(node, val);
            return;
        }
        push(node, l, r);
        int mid = l + (r - l) / 2;
        update(2 * node + 1, l, mid, ql, qr, val);
        update(2 * node + 2, mid + 1, r, ql, qr, val);
        tree[node] = min(tree[2 * node + 1], tree[2 * node + 2]);
    }

    long long query(int node, int l, int r, int ql, int qr) {
        if (qr < l || r < ql) return INF;
        if (ql <= l && r <= qr) return tree[node];
        push(node, l, r);
        int mid = l + (r - l) / 2;
        return min(
            query(2 * node + 1, l, mid, ql, qr),
            query(2 * node + 2, mid + 1, r, ql, qr)
        );
    }

public:
    explicit LazySegTreeMin(const vector<long long>& arr) : n(static_cast<int>(arr.size())) {
        if (n == 0) return;
        tree.assign(4 * n, INF);
        lazy.assign(4 * n, 0);
        build(0, 0, n - 1, arr);
    }

    void update(int ql, int qr, long long val) {
        if (ql > qr || n == 0) return;
        update(0, 0, n - 1, ql, qr, val);
    }

    long long query(int ql, int qr) {
        if (ql > qr || n == 0) return INF;
        return query(0, 0, n - 1, ql, qr);
    }
};

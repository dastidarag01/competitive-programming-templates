#pragma once
#include <vector>

/*
 * Lazy Segment Tree: range add and point query — 0-based [0, n - 1], inclusive [l, r].
 * Complexity: O(n) build, O(log n) update & query.
 * Usage:
 *   LazySegTreePoint st(arr);
 *   st.update(l, r, delta);          // adds delta to arr[l..r]
 *   long long val = st.query(idx);
 */
class LazySegTreePoint {
private:
    int n;
    vector<long long> lazy;

    void build(int node, int l, int r, const vector<long long>& arr) {
        if (l == r) {
            lazy[node] = arr[l];
            return;
        }
        int mid = l + (r - l) / 2;
        build(2 * node + 1, l, mid, arr);
        build(2 * node + 2, mid + 1, r, arr);
    }

    void push(int node, int l, int r) {
        if (l == r || lazy[node] == 0) return;
        lazy[2 * node + 1] += lazy[node];
        lazy[2 * node + 2] += lazy[node];
        lazy[node] = 0;
    }

    void update(int node, int l, int r, int ql, int qr, long long val) {
        if (qr < l || r < ql) return;
        if (ql <= l && r <= qr) {
            lazy[node] += val;
            return;
        }
        push(node, l, r);
        int mid = l + (r - l) / 2;
        update(2 * node + 1, l, mid, ql, qr, val);
        update(2 * node + 2, mid + 1, r, ql, qr, val);
    }

    long long query(int node, int l, int r, int idx) {
        if (l == r) return lazy[node];
        push(node, l, r);
        int mid = l + (r - l) / 2;
        if (idx <= mid) {
            return query(2 * node + 1, l, mid, idx);
        }
        return query(2 * node + 2, mid + 1, r, idx);
    }

public:
    explicit LazySegTreePoint(const vector<long long>& arr) : n(static_cast<int>(arr.size())) {
        if (n == 0) return;
        lazy.assign(4 * n, 0);
        build(0, 0, n - 1, arr);
    }

    void update(int ql, int qr, long long val) {
        if (ql > qr || n == 0) return;
        update(0, 0, n - 1, ql, qr, val);
    }

    long long query(int idx) {
        return query(0, 0, n - 1, idx);
    }
};

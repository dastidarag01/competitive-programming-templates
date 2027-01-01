#pragma once
#include <vector>

/*
 * Lazy Segment Tree: range chmax and range max query with ID tracking — 0-based [0, n - 1].
 * Complexity: O(n) build, O(log n) update & query.
 * Notes: Ties break in favor of larger id. Supports negative values via hasLazy flag.
 * Usage:
 *   vector<LazySegTreeChmax::Node> init(n);
 *   for (int i = 0; i < n; i++) init[i] = {arr[i], i};
 *   LazySegTreeChmax st(init);
 *   st.update(l, r, {newVal, queryId});
 *   auto best = st.query(l, r);      // best.val, best.id
 */
class LazySegTreeChmax {
public:
    static constexpr long long NEG_INF = -4000000000000000000LL;

    struct Node {
        long long val;
        int id;

        Node(long long v = NEG_INF, int idx = -1) : val(v), id(idx) {}
    };

private:
    int n;
    vector<Node> tree, lazy;
    vector<bool> hasLazy;

    static Node merge(const Node& left, const Node& right) {
        if (left.val != right.val) return (left.val > right.val) ? left : right;
        return (left.id >= right.id) ? left : right;
    }

    void build(int node, int l, int r, const vector<Node>& arr) {
        if (l == r) {
            tree[node] = arr[l];
            return;
        }
        int mid = l + (r - l) / 2;
        build(2 * node + 1, l, mid, arr);
        build(2 * node + 2, mid + 1, r, arr);
        tree[node] = merge(tree[2 * node + 1], tree[2 * node + 2]);
    }

    void apply(int node, const Node& val) {
        tree[node] = merge(tree[node], val);
        if (hasLazy[node]) {
            lazy[node] = merge(lazy[node], val);
        } else {
            lazy[node] = val;
            hasLazy[node] = true;
        }
    }

    void push(int node, int l, int r) {
        if (l == r || !hasLazy[node]) return;
        apply(2 * node + 1, lazy[node]);
        apply(2 * node + 2, lazy[node]);
        hasLazy[node] = false;
    }

    void update(int node, int l, int r, int ql, int qr, const Node& val) {
        if (qr < l || r < ql) return;
        if (ql <= l && r <= qr) {
            apply(node, val);
            return;
        }
        push(node, l, r);
        int mid = l + (r - l) / 2;
        update(2 * node + 1, l, mid, ql, qr, val);
        update(2 * node + 2, mid + 1, r, ql, qr, val);
        tree[node] = merge(tree[2 * node + 1], tree[2 * node + 2]);
    }

    Node query(int node, int l, int r, int ql, int qr) {
        if (qr < l || r < ql) return Node();
        if (ql <= l && r <= qr) return tree[node];
        push(node, l, r);
        int mid = l + (r - l) / 2;
        return merge(
            query(2 * node + 1, l, mid, ql, qr),
            query(2 * node + 2, mid + 1, r, ql, qr)
        );
    }

public:
    explicit LazySegTreeChmax(const vector<Node>& arr) : n(static_cast<int>(arr.size())) {
        if (n == 0) return;
        tree.assign(4 * n, Node());
        lazy.assign(4 * n, Node());
        hasLazy.assign(4 * n, false);
        build(0, 0, n - 1, arr);
    }

    void update(int ql, int qr, const Node& val) {
        if (ql > qr || n == 0) return;
        update(0, 0, n - 1, ql, qr, val);
    }

    Node query(int ql, int qr) {
        if (ql > qr || n == 0) return Node();
        return query(0, 0, n - 1, ql, qr);
    }
};

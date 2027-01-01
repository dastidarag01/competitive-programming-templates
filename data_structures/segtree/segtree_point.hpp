#pragma once
#include <vector>

/*
 * Segment Tree: point assignment and range minimum query — 0-based [0, n - 1].
 * Complexity: O(n) build, O(log n) update & query.
 * Notes: To customize operation (e.g., sum/max/gcd), edit Node default and merge().
 * Usage:
 *   SegTreePoint st(arr);
 *   st.update(idx, newVal);          // assigns arr[idx] = newVal
 *   long long mn = st.query(l, r).val;
 */
class SegTreePoint {
public:
    static constexpr long long INF = 4000000000000000000LL;

    struct Node {
        long long val;

        explicit Node(long long v = INF) : val(v) {}
    };

private:
    int n;
    vector<Node> tree;

    static Node merge(const Node& left, const Node& right) {
        return (left.val < right.val) ? left : right;
    }

    void build(int node, int l, int r, const vector<long long>& arr) {
        if (l == r) {
            tree[node] = Node(arr[l]);
            return;
        }
        int mid = l + (r - l) / 2;
        build(2 * node + 1, l, mid, arr);
        build(2 * node + 2, mid + 1, r, arr);
        tree[node] = merge(tree[2 * node + 1], tree[2 * node + 2]);
    }

    void update(int node, int l, int r, int idx, long long val) {
        if (l == r) {
            tree[node] = Node(val);
            return;
        }
        int mid = l + (r - l) / 2;
        if (idx <= mid) {
            update(2 * node + 1, l, mid, idx, val);
        } else {
            update(2 * node + 2, mid + 1, r, idx, val);
        }
        tree[node] = merge(tree[2 * node + 1], tree[2 * node + 2]);
    }

    Node query(int node, int l, int r, int ql, int qr) const {
        if (qr < l || r < ql) return Node();
        if (ql <= l && r <= qr) return tree[node];
        int mid = l + (r - l) / 2;
        return merge(
            query(2 * node + 1, l, mid, ql, qr),
            query(2 * node + 2, mid + 1, r, ql, qr)
        );
    }

public:
    explicit SegTreePoint(const vector<long long>& arr) : n(static_cast<int>(arr.size())) {
        if (n == 0) return;
        tree.assign(4 * n, Node());
        build(0, 0, n - 1, arr);
    }

    void update(int idx, long long val) {
        update(0, 0, n - 1, idx, val);
    }

    Node query(int ql, int qr) const {
        if (ql > qr || n == 0) return Node();
        return query(0, 0, n - 1, ql, qr);
    }
};

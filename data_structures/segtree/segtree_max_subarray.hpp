#pragma once
#include <algorithm>
#include <vector>

/*
 * Segment Tree: point assignment and max non-empty subarray sum — 0-based [0, n - 1].
 * Complexity: O(n) build, O(log n) update & query.
 * Notes: Safe on all-negative arrays; out-of-range Node has empty == true.
 * Usage:
 *   SegTreeMaxSubarray st(arr);
 *   st.update(idx, newVal);
 *   long long ans = st.query(l, r).best;
 */
class SegTreeMaxSubarray {
public:
    struct Node {
        long long best, pref, suff, sum;
        bool empty;

        Node() : best(0), pref(0), suff(0), sum(0), empty(true) {}
        explicit Node(long long val) : best(val), pref(val), suff(val), sum(val), empty(false) {}
    };

private:
    int n;
    vector<Node> tree;

    static Node merge(const Node& left, const Node& right) {
        if (left.empty) return right;
        if (right.empty) return left;
        Node res;
        res.empty = false;
        res.sum = left.sum + right.sum;
        res.pref = max(left.pref, left.sum + right.pref);
        res.suff = max(right.suff, left.suff + right.sum);
        res.best = max({left.best, right.best, left.suff + right.pref});
        return res;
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
    explicit SegTreeMaxSubarray(const vector<long long>& arr) : n(static_cast<int>(arr.size())) {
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

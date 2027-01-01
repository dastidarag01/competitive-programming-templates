#pragma once
#include <vector>

/*
 * Fenwick Tree (Binary Indexed Tree) — 0-based [0, n - 1], point add & prefix/range sum.
 * Complexity: O(n) build from vector, O(log n) update / query / kth.
 * Notes:
 *   - prefixQuery(-1) == 0 and rangeQuery(l, r) == 0 when l > r.
 *   - kth(k) requires all values >= 0; returns 0 if k <= 0, or n if total sum < k.
 * Usage:
 *   FenwickTree ft(arr);             // or FenwickTree ft(n);
 *   ft.update(idx, delta);
 *   long long s = ft.rangeQuery(l, r);
 *   int pos = ft.kth(k);             // smallest idx with prefixQuery(idx) >= k
 */
class FenwickTree {
private:
    int n;
    vector<long long> bit;

public:
    explicit FenwickTree(int size) : n(size), bit(size + 1, 0) {}

    // O(n) build from 0-based array
    explicit FenwickTree(const vector<long long>& arr) : n(static_cast<int>(arr.size())), bit(n + 1, 0) {
        for (int i = 0; i < n; i++) {
            bit[i + 1] += arr[i];
            int parent = (i + 1) + ((i + 1) & -(i + 1));
            if (parent <= n) {
                bit[parent] += bit[i + 1];
            }
        }
    }

    void update(int idx, long long delta) {
        for (int i = idx + 1; i <= n; i += i & -i) {
            bit[i] += delta;
        }
    }

    long long prefixQuery(int idx) const {
        if (idx < 0) return 0;
        long long sum = 0;
        for (int i = idx + 1; i > 0; i -= i & -i) {
            sum += bit[i];
        }
        return sum;
    }

    long long rangeQuery(int l, int r) const {
        if (l > r) return 0;
        return prefixQuery(r) - prefixQuery(l - 1);
    }

    // Smallest 0-based index with prefixQuery(idx) >= k (assumes non-negative values)
    // Returns 0 if k <= 0, or n if total sum < k
    int kth(long long k) const {
        if (k <= 0) return 0;
        int pos = 0;
        int bitMask = 1;
        while ((bitMask << 1) <= n) {
            bitMask <<= 1;
        }
        for (; bitMask > 0; bitMask >>= 1) {
            int next = pos + bitMask;
            if (next <= n && bit[next] < k) {
                k -= bit[next];
                pos = next;
            }
        }
        return pos;
    }
};

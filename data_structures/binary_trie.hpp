#pragma once
#include <vector>

/*
 * Dynamic vector-backed Binary Trie for non-negative integers in [0, 2^bits - 1].
 * Complexity: O(bits) per operation (~12 B/node, zero leaks).
 * Notes:
 *   - erase(x) is safe even if x is absent (returns false).
 *   - maxXor(x) and minXor(x) return -1 if the trie is empty.
 * Usage:
 *   BinaryTrie trie(30, 2 * n);      // optional reserveNodes hint
 *   trie.insert(x);
 *   int cnt = trie.countXorGreater(x, k);
 *   long long best = trie.maxXor(x);
 *   trie.erase(x);
 */
class BinaryTrie {
private:
    struct Node {
        int child[2] = {0, 0};
        int cnt = 0;
    };

    int maxBits;
    vector<Node> nodes;

public:
    explicit BinaryTrie(int bits = 30, int reserveNodes = 0) : maxBits(bits) {
        if (reserveNodes > 0) {
            nodes.reserve(reserveNodes);
        }
        nodes.push_back(Node{});
    }

    int size() const {
        return nodes[0].cnt;
    }

    void insert(long long x) {
        int cur = 0;
        nodes[cur].cnt++;
        for (int b = maxBits - 1; b >= 0; b--) {
            int bit = static_cast<int>((x >> b) & 1LL);
            if (nodes[cur].child[bit] == 0) {
                nodes[cur].child[bit] = static_cast<int>(nodes.size());
                nodes.push_back(Node{});
            }
            cur = nodes[cur].child[bit];
            nodes[cur].cnt++;
        }
    }

    int count(long long x) const {
        int cur = 0;
        for (int b = maxBits - 1; b >= 0; b--) {
            int bit = static_cast<int>((x >> b) & 1LL);
            int next = nodes[cur].child[bit];
            if (next == 0 || nodes[next].cnt == 0) return 0;
            cur = next;
        }
        return nodes[cur].cnt;
    }

    // Safely removes one occurrence of x; returns false if x is absent
    bool erase(long long x) {
        if (count(x) == 0) return false;
        int cur = 0;
        nodes[cur].cnt--;
        for (int b = maxBits - 1; b >= 0; b--) {
            int bit = static_cast<int>((x >> b) & 1LL);
            cur = nodes[cur].child[bit];
            nodes[cur].cnt--;
        }
        return true;
    }

    // Counts inserted values y such that (x ^ y) > k
    int countXorGreater(long long x, long long k) const {
        if (k < 0) return size();
        if (maxBits < 63 && k >= (1LL << maxBits)) return 0;
        int cur = 0;
        int res = 0;
        for (int b = maxBits - 1; b >= 0; b--) {
            if (cur == 0 && b != maxBits - 1) break;
            int bx = static_cast<int>((x >> b) & 1LL);
            int bk = static_cast<int>((k >> b) & 1LL);
            if (bk == 0) {
                int diffChild = nodes[cur].child[bx ^ 1];
                if (diffChild != 0) res += nodes[diffChild].cnt;
                int sameChild = nodes[cur].child[bx];
                if (sameChild == 0 || nodes[sameChild].cnt == 0) break;
                cur = sameChild;
            } else {
                int diffChild = nodes[cur].child[bx ^ 1];
                if (diffChild == 0 || nodes[diffChild].cnt == 0) break;
                cur = diffChild;
            }
        }
        return res;
    }

    // Maximum value of (x ^ y) over inserted y; returns -1 if trie is empty
    long long maxXor(long long x) const {
        if (size() == 0) return -1;
        int cur = 0;
        long long res = 0;
        for (int b = maxBits - 1; b >= 0; b--) {
            int bx = static_cast<int>((x >> b) & 1LL);
            int want = bx ^ 1;
            int next = nodes[cur].child[want];
            if (next != 0 && nodes[next].cnt > 0) {
                res |= (1LL << b);
                cur = next;
            } else {
                cur = nodes[cur].child[bx];
            }
        }
        return res;
    }

    // Minimum value of (x ^ y) over inserted y; returns -1 if trie is empty
    long long minXor(long long x) const {
        if (size() == 0) return -1;
        int cur = 0;
        long long res = 0;
        for (int b = maxBits - 1; b >= 0; b--) {
            int bx = static_cast<int>((x >> b) & 1LL);
            int next = nodes[cur].child[bx];
            if (next != 0 && nodes[next].cnt > 0) {
                cur = next;
            } else {
                res |= (1LL << b);
                cur = nodes[cur].child[bx ^ 1];
            }
        }
        return res;
    }
};

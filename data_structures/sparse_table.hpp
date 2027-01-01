#pragma once
#include <algorithm>
#include <vector>

/*
 * Sparse Table for static range queries — 0-based [0, n - 1], inclusive [l, r].
 * Complexity: O(n log n) build & space; O(1) queryIdempotent, O(log n) queryAssociative.
 * Notes:
 *   - Default is range minimum. Presets for combine() / IDENTITY:
 *     min: min(a, b), 4e18  |  max: max(a, b), -4e18  |  gcd: std::gcd(a, b), 0
 * Usage:
 *   SparseTable st(arr);
 *   long long mn = st.queryIdempotent(l, r);   // O(1) for min/max/gcd/AND/OR
 *   long long sm = st.queryAssociative(l, r);  // O(log n) for sum/XOR
 */
class SparseTable {
private:
    int n, maxLog;
    vector<vector<long long>> table;
    vector<int> logTable;

    // Modify combine() and IDENTITY for other associative/idempotent operations
    static constexpr long long IDENTITY = 4000000000000000000LL;

    static long long combine(long long a, long long b) {
        return min(a, b);
    }

public:
    explicit SparseTable(const vector<long long>& arr) : n(static_cast<int>(arr.size())), maxLog(0) {
        if (n == 0) return;

        logTable.assign(n + 1, 0);
        for (int i = 2; i <= n; i++) {
            logTable[i] = logTable[i >> 1] + 1;
        }
        maxLog = logTable[n] + 1;

        table.assign(maxLog, vector<long long>(n, IDENTITY));
        table[0] = arr;
        for (int k = 1; k < maxLog; k++) {
            int half = 1 << (k - 1);
            int limit = n - (1 << k);
            for (int i = 0; i <= limit; i++) {
                table[k][i] = combine(table[k - 1][i], table[k - 1][i + half]);
            }
        }
    }

    // O(1) query for idempotent operations (min, max, gcd, bitwise AND/OR)
    long long queryIdempotent(int l, int r) const {
        int k = logTable[r - l + 1];
        return combine(table[k][l], table[k][r - (1 << k) + 1]);
    }

    // O(log n) query for general associative operations (e.g., sum, XOR)
    long long queryAssociative(int l, int r) const {
        long long res = IDENTITY;
        int cur = l;
        while (cur <= r) {
            int k = logTable[r - cur + 1];
            res = combine(res, table[k][cur]);
            cur += (1 << k);
        }
        return res;
    }
};

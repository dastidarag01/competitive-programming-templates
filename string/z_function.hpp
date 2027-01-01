#pragma once
#include <algorithm>
#include <string>
#include <vector>

/*
 * Z-function: z[i] = LCP length of s and s[i..n-1] (z[0] = 0).
 * Complexity: O(n).
 * Usage:
 *   vector<int> z = zFunction(pattern + "#" + text);
 *   // Match starts at i in text if z[m + 1 + i] == m (where m = pattern.size(), '#' unused)
 */
inline vector<int> zFunction(const string& s) {
    int n = static_cast<int>(s.size());
    vector<int> z(n, 0);
    int l = 0, r = 0;
    for (int i = 1; i < n; i++) {
        if (i <= r) {
            z[i] = min(r - i + 1, z[i - l]);
        }
        while (i + z[i] < n && s[z[i]] == s[i + z[i]]) {
            z[i]++;
        }
        if (i + z[i] - 1 > r) {
            l = i;
            r = i + z[i] - 1;
        }
    }
    return z;
}

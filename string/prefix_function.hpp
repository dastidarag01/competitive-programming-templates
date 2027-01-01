#pragma once
#include <string>
#include <vector>

/*
 * KMP prefix function: pi[i] = length of longest proper prefix of s[0..i] matching a suffix.
 * Complexity: O(n).
 * Usage:
 *   vector<int> pi = prefixFunction(pattern + "#" + text);
 *   // Match ends at i in text if pi[m + 1 + i] == m (where m = pattern.size(), '#' unused)
 */
inline vector<int> prefixFunction(const string& s) {
    int n = static_cast<int>(s.size());
    vector<int> pi(n, 0);
    for (int i = 1; i < n; i++) {
        int j = pi[i - 1];
        while (j > 0 && s[i] != s[j]) {
            j = pi[j - 1];
        }
        if (s[i] == s[j]) {
            j++;
        }
        pi[i] = j;
    }
    return pi;
}

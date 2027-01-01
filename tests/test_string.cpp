#include <cassert>
#include <iostream>
#include <random>
#include <string>
#include <vector>

using namespace std;

#include "string/prefix_function.hpp"
#include "string/rolling_hash.hpp"
#include "string/z_function.hpp"

vector<int> brutePrefixFunction(const string& s) {
    int n = static_cast<int>(s.size());
    vector<int> pi(n, 0);
    for (int i = 0; i < n; i++) {
        for (int len = 1; len <= i; len++) {
            if (s.substr(0, len) == s.substr(i - len + 1, len)) {
                pi[i] = len;
            }
        }
    }
    return pi;
}

vector<int> bruteZFunction(const string& s) {
    int n = static_cast<int>(s.size());
    vector<int> z(n, 0);
    for (int i = 1; i < n; i++) {
        while (i + z[i] < n && s[z[i]] == s[i + z[i]]) {
            z[i]++;
        }
    }
    return z;
}

void testStrings() {
    vector<string> fixedCases = {
        "",
        "a",
        "aaaaaaa",
        "abababab",
        "abacaba",
        "abcabcd",
        "aabxaabxcaabxaabxay"
    };
    for (const string& s : fixedCases) {
        assert(prefixFunction(s) == brutePrefixFunction(s));
        assert(zFunction(s) == bruteZFunction(s));
    }

    mt19937 rng(505);
    for (int trial = 0; trial < 200; trial++) {
        int n = static_cast<int>(rng() % 50);
        int alpha = 1 + static_cast<int>(rng() % 4);
        string s;
        s.reserve(n);
        for (int i = 0; i < n; i++) {
            s.push_back(static_cast<char>('a' + (rng() % alpha)));
        }
        assert(prefixFunction(s) == brutePrefixFunction(s));
        assert(zFunction(s) == bruteZFunction(s));
    }
    cout << "[PASS] prefixFunction & zFunction\n";
}

void testRollingHash() {
    RollingHash emptyHash("");
    assert(emptyHash.length() == 0);
    assert(emptyHash.getHash(0, -1) == (pair<long long, long long>{0, 0}));

    string a = "abacaba";
    string b = "xyzabacaba";
    RollingHash ha(a), hb(b);
    assert(ha.getHash(0, 6) == hb.getHash(3, 9));
    assert(ha.equalSubstr(0, 2, 4, 6));
    assert(!ha.equalSubstr(0, 2, 1, 3));
    assert(!ha.equalSubstr(0, 1, 0, 2));

    mt19937 rng(808);
    for (int trial = 0; trial < 40; trial++) {
        int n = 1 + static_cast<int>(rng() % 30);
        string s;
        s.reserve(n);
        for (int i = 0; i < n; i++) {
            s.push_back(static_cast<char>('a' + (rng() % 3)));
        }
        RollingHash rh(s);
        for (int l1 = 0; l1 < n; l1++) {
            for (int r1 = l1; r1 < n; r1++) {
                int len = r1 - l1 + 1;
                for (int l2 = 0; l2 + len <= n; l2++) {
                    int r2 = l2 + len - 1;
                    bool expected = (s.substr(l1, len) == s.substr(l2, len));
                    assert(rh.equalSubstr(l1, r1, l2, r2) == expected);
                }
            }
        }
    }
    cout << "[PASS] RollingHash\n";
}

int main() {
    testStrings();
    testRollingHash();
    return 0;
}

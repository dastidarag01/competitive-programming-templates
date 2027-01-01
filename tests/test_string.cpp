#include <cassert>
#include <iostream>
#include <random>
#include <string>
#include <vector>

using namespace std;

#include "string/prefix_function.hpp"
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

int main() {
    testStrings();
    return 0;
}

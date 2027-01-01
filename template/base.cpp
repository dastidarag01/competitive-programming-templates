/*
 * Contest starter template (macro-free C++17, portable across GCC & Clang).
 * Compile:
 *   g++ -std=c++17 -O2 -Wall -Wextra sol.cpp -o sol
 *   g++ -std=c++17 -O2 -DLOCAL -fsanitize=address,undefined sol.cpp -o sol
 *   clang++ -std=c++17 -O2 -Wl,-stack_size,0x10000000 sol.cpp -o sol  (macOS 256MB stack)
 * Notes:
 *   - trace(x, y) prints to stderr only when compiled with -DLOCAL.
 *   - For single-test problems, comment out `cin >> testCases;`.
 */
#if defined(__GNUC__) && !defined(__clang__)
#include <bits/stdc++.h>
#else
#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <iostream>
#include <limits>
#include <map>
#include <numeric>
#include <queue>
#include <random>
#include <set>
#include <stack>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>
#endif

using namespace std;

using ll = long long;
using ld = long double;

#ifdef LOCAL
template <typename T>
void debugPrint(const char* name, T&& arg) {
    cerr << name << " : " << arg << '\n';
}

template <typename T, typename... Args>
void debugPrint(const char* names, T&& arg, Args&&... args) {
    const char* comma = strchr(names + 1, ',');
    cerr.write(names, comma - names) << " : " << arg << " | ";
    debugPrint(comma + 1, forward<Args>(args)...);
}
#define trace(...) debugPrint(#__VA_ARGS__, __VA_ARGS__)
#else
#define trace(...) ((void)0)
#endif

[[maybe_unused]] constexpr ll INF = 4e18;
[[maybe_unused]] constexpr ll MOD = 1000000007LL;

// Interactive query helper: prints "? v0 v1 ...", flushes stdout, and reads the judge's reply.
// Usage: long long res = ask({l, r});
ll ask(const vector<ll>& query) {
    cout << "?";
    for (ll val : query) {
        cout << ' ' << val;
    }
    cout << '\n' << flush;
    ll response = 0;
    cin >> response;
    return response;
}

void solve() {

}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int testCases = 1;
    cin >> testCases;
    for (int t = 1; t <= testCases; t++) {
        solve();
    }
    return 0;
}

/*
// Google-style case output
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int testCases = 1;
    cin >> testCases;
    for (int t = 1; t <= testCases; t++) {
        cout << "Case #" << t << ": ";
        solve();
    }
    return 0;
}

// Local file redirection
#ifndef ONLINE_JUDGE
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
#endif

// GCC optimization pragmas (only enable if needed)
#pragma GCC optimize("O3,unroll-loops")
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")
*/

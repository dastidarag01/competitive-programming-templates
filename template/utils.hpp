#pragma once
#include <algorithm>
#include <chrono>
#include <cstdint>
#include <iostream>
#include <random>
#include <string>
#include <vector>

/*
 * 64-bit Mersenne Twister wrapper for randomized algorithms and stress tests.
 * Usage:
 *   RNG rng;                        // clock-seeded (use RNG rng(42) for reproducible runs)
 *   long long x = rng.randomLong(1, 100);
 *   int idx = rng.randomInt(0, n - 1);
 */
class RNG {
private:
    mt19937_64 engine;

public:
    RNG() : engine(static_cast<uint64_t>(chrono::steady_clock::now().time_since_epoch().count())) {}

    explicit RNG(uint64_t seed) : engine(seed) {}

    long long randomLong(long long lo = 0, long long hi = 10) {
        uniform_int_distribution<long long> dist(lo, hi);
        return dist(engine);
    }

    int randomInt(int lo = 0, int hi = 10) {
        uniform_int_distribution<int> dist(lo, hi);
        return dist(engine);
    }
};

/*
 * Safe __int128 stream I/O using string parsing (avoids buffer overflow & INT128_MIN bugs).
 * Usage:
 *   __int128 x;
 *   cin >> x;
 *   cout << x << '\n';
 */
#ifdef __SIZEOF_INT128__
inline ostream& operator<<(ostream& os, __int128 value) {
    if (value == 0) return os << '0';
    bool negative = value < 0;
    __uint128_t mag = negative
        ? static_cast<__uint128_t>(-(value + 1)) + 1
        : static_cast<__uint128_t>(value);
    string out;
    while (mag > 0) {
        out.push_back(static_cast<char>('0' + (mag % 10)));
        mag /= 10;
    }
    if (negative) out.push_back('-');
    reverse(out.begin(), out.end());
    return os << out;
}

inline istream& operator>>(istream& is, __int128& value) {
    string s;
    if (!(is >> s)) return is;
    size_t idx = 0;
    bool negative = false;
    if (s[idx] == '-') {
        negative = true;
        idx++;
    } else if (s[idx] == '+') {
        idx++;
    }
    __uint128_t mag = 0;
    for (; idx < s.size(); idx++) {
        mag = mag * 10 + static_cast<unsigned>(s[idx] - '0');
    }
    if (negative) {
        value = -static_cast<__int128>(mag - 1) - 1;
    } else {
        value = static_cast<__int128>(mag);
    }
    return is;
}
#endif

/*
 * Coordinate compression: maps arbitrary values to dense 0-based ranks [0, k - 1].
 * Complexity: O(n log n) build, O(log n) lookup.
 * Usage:
 *   vector<long long> coords = compressCoords(a);
 *   int id = compressedIndex(coords, a[i]);  // 0-based rank
 */
inline vector<long long> compressCoords(vector<long long> vals) {
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    return vals;
}

// Returns 0-based compressed index of val in sorted unique coords
inline int compressedIndex(const vector<long long>& coords, long long val) {
    return static_cast<int>(lower_bound(coords.begin(), coords.end(), val) - coords.begin());
}

/*
 * Anti-hash collision functor for unordered_map / gp_hash_table (safe against Codeforces hacks).
 * Usage:
 *   unordered_map<long long, int, SplitMixHash> freq;
 *   freq[x]++;
 */
struct SplitMixHash {
    static uint64_t splitmix64(uint64_t x) {
        x += 0x9e3779b97f4a7c15ULL;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
        x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
        return x ^ (x >> 31);
    }

    size_t operator()(uint64_t x) const {
        static const uint64_t fixedRandom =
            static_cast<uint64_t>(chrono::steady_clock::now().time_since_epoch().count());
        return static_cast<size_t>(splitmix64(x + fixedRandom));
    }
};

/*
 * Comparator functor: orders strings by length first, then lexicographically.
 * Usage:
 *   set<string, StringLengthCmp> s;
 *   sort(words.begin(), words.end(), StringLengthCmp{});
 */
struct StringLengthCmp {
    bool operator()(const string& a, const string& b) const {
        if (a.size() != b.size()) return a.size() < b.size();
        return a < b;
    }
};

/*
// GNU PBDS Ordered Set (GCC only)
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;

template <typename T>
using OrderedSet = tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;

// order_of_key(k): number of elements strictly smaller than k
// find_by_order(k): iterator to k-th smallest element (0-indexed)
*/

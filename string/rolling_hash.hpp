#pragma once
#include <chrono>
#include <cstdint>
#include <random>
#include <string>
#include <utility>
#include <vector>

/*
 * Double rolling polynomial hash with a shared randomized base (anti-hack) — 0-based.
 * Complexity: O(n) build, O(1) getHash / equalSubstr.
 * Notes: Ranges [l, r] are inclusive. Hashes from different RollingHash instances are comparable.
 * Usage:
 *   RollingHash ha(a), hb(b);
 *   bool same = ha.getHash(l1, r1) == hb.getHash(l2, r2);
 *   bool eq = ha.equalSubstr(l1, r1, l2, r2);
 */
class RollingHash {
private:
    static constexpr long long MOD1 = 1000000007LL;
    static constexpr long long MOD2 = 1000000009LL;

    int n;
    vector<long long> pref1, pref2;

    static long long base() {
        static const long long b = []() {
            mt19937_64 rng(static_cast<uint64_t>(chrono::steady_clock::now().time_since_epoch().count()));
            uniform_int_distribution<long long> dist(256, 1000000);
            return dist(rng);
        }();
        return b;
    }

    static vector<long long>& pow1() {
        static vector<long long> p = {1};
        return p;
    }

    static vector<long long>& pow2() {
        static vector<long long> p = {1};
        return p;
    }

    static void ensurePowers(int len) {
        auto& p1 = pow1();
        auto& p2 = pow2();
        long long b = base();
        while (static_cast<int>(p1.size()) <= len) {
            p1.push_back((p1.back() * b) % MOD1);
            p2.push_back((p2.back() * b) % MOD2);
        }
    }

public:
    explicit RollingHash(const string& s) : n(static_cast<int>(s.size())), pref1(n + 1, 0), pref2(n + 1, 0) {
        ensurePowers(n);
        long long b = base();
        for (int i = 0; i < n; i++) {
            long long ch = static_cast<unsigned char>(s[i]) + 1;
            pref1[i + 1] = (pref1[i] * b + ch) % MOD1;
            pref2[i + 1] = (pref2[i] * b + ch) % MOD2;
        }
    }

    int length() const {
        return n;
    }

    // Inclusive 0-based substring hash for s[l..r]; returns {0, 0} if l > r
    pair<long long, long long> getHash(int l, int r) const {
        if (l > r) return {0, 0};
        int len = r - l + 1;
        long long h1 = (pref1[r + 1] - (pref1[l] * pow1()[len]) % MOD1 + MOD1) % MOD1;
        long long h2 = (pref2[r + 1] - (pref2[l] * pow2()[len]) % MOD2 + MOD2) % MOD2;
        return {h1, h2};
    }

    bool equalSubstr(int l1, int r1, int l2, int r2) const {
        return (r1 - l1 == r2 - l2) && getHash(l1, r1) == getHash(l2, r2);
    }
};

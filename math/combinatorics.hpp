#pragma once
#include <vector>
#include "math/modint.hpp"

/*
 * Precomputed factorials & inverse factorials over ModInt<MOD> (prime MOD).
 * Complexity: O(maxN) build, O(1) nCr / nPr / factorial / invFactorial.
 * Notes: Returns 0 if r < 0 or r > n; nCr(0, 0) == 1.
 * Usage:
 *   Combinatorics<998244353> comb(200000);
 *   auto ways = comb.nCr(n, r);      // returns ModInt<998244353>
 */
template <long long MOD>
class Combinatorics {
private:
    int limit;
    vector<ModInt<MOD>> fact, invFact;

public:
    explicit Combinatorics(int maxN)
        : limit(maxN), fact(maxN + 1, 1), invFact(maxN + 1, 1) {
        for (int i = 1; i <= limit; i++) {
            fact[i] = fact[i - 1] * i;
        }
        invFact[limit] = fact[limit].inv();
        for (int i = limit; i >= 1; i--) {
            invFact[i - 1] = invFact[i] * i;
        }
    }

    ModInt<MOD> factorial(int n) const {
        return fact[n];
    }

    ModInt<MOD> invFactorial(int n) const {
        return invFact[n];
    }

    ModInt<MOD> nCr(int n, int r) const {
        if (r < 0 || r > n || n < 0 || n > limit) return ModInt<MOD>(0);
        return fact[n] * invFact[r] * invFact[n - r];
    }

    ModInt<MOD> nPr(int n, int r) const {
        if (r < 0 || r > n || n < 0 || n > limit) return ModInt<MOD>(0);
        return fact[n] * invFact[n - r];
    }
};

/*
 * Pascal's triangle table for O(1) nCr modulo any runtime (including composite) modulus.
 * Complexity: O(maxN^2) build & space, O(1) nCr.
 * Notes: Returns 0 if r < 0 or r > n; nCr(0, 0) == 1 (for mod > 1).
 * Usage:
 *   PascalTable pascal(500, mod);
 *   long long ways = pascal.nCr(n, r);
 */
class PascalTable {
private:
    int limit;
    long long mod;
    vector<vector<long long>> comb;

public:
    PascalTable(int maxN, long long modulus)
        : limit(maxN), mod(modulus), comb(maxN + 1, vector<long long>(maxN + 1, 0)) {
        for (int i = 0; i <= limit; i++) {
            comb[i][0] = 1 % mod;
            for (int j = 1; j <= i; j++) {
                comb[i][j] = (comb[i - 1][j - 1] + comb[i - 1][j]) % mod;
            }
        }
    }

    long long nCr(int n, int r) const {
        if (r < 0 || r > n || n < 0 || n > limit) return 0;
        return comb[n][r];
    }
};

#pragma once
#include <vector>
#include "math/modint.hpp"

// O(maxN) precomputation for O(1) nCr and nPr queries returning ModInt<MOD> (prime MOD)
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

// Pascal's triangle table for O(1) nCr modulo any integer (works for composite/runtime mod)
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

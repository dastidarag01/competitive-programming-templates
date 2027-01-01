#include <cassert>
#include <iostream>
#include <vector>

using namespace std;

#include "math/combinatorics.hpp"
#include "math/number_theory.hpp"
#include "math/sieve.hpp"

void testNumberTheory() {
    assert(gcdLong(0, 0) == 0);
    assert(gcdLong(0, 12) == 12);
    assert(gcdLong(12, 0) == 12);
    assert(gcdLong(-18, 24) == 6);
    assert(gcdLong(17, 13) == 1);

    assert(eulerPhi(0) == 0);
    assert(eulerPhi(-5) == 0);
    for (int n = 1; n <= 400; n++) {
        int expected = 0;
        for (int k = 1; k <= n; k++) {
            if (gcdLong(k, n) == 1) expected++;
        }
        assert(eulerPhi(n) == expected);
    }

    const long long mod = 1000000007LL;
    assert(modPow(0, 0, mod) == 1);
    assert(modPow(0, 5, mod) == 0);
    assert(modPow(2, 0, mod) == 1);
    assert(modPow(2, 10, mod) == 1024);
    assert(modPow(5, -1, mod) == 0);
    assert(modPow(5, 3, 1) == 0);
    assert(modPow(-3, 5, mod) == modSub(0, 243, mod));
    assert(modAdd(mod - 2, 5, mod) == 3);
    assert(modSub(3, 5, mod) == mod - 2);
    assert(modMul(-3, 4, mod) == mod - 12);

    for (long long a = 1; a <= 50; a++) {
        assert(modMul(a, modInv(a, mod), mod) == 1);
    }
    cout << "[PASS] NumberTheory\n";
}

void testSieve() {
    const int limit = 5000;
    Sieve sieve(limit);

    assert(!sieve.isPrime(0));
    assert(!sieve.isPrime(1));
    assert(sieve.isPrime(2));
    assert(sieve.smallestPrimeFactor(1) == 1);

    for (int x = 1; x <= limit; x++) {
        auto factors = sieve.factorize(x);
        long long prod = 1;
        int prevP = 0;
        for (auto [p, exp] : factors) {
            assert(sieve.isPrime(p));
            assert(p > prevP);
            assert(exp >= 1);
            prevP = p;
            for (int i = 0; i < exp; i++) prod *= p;
        }
        assert(prod == x);
    }
    cout << "[PASS] Sieve\n";
}

void testCombinatorics() {
    const long long mod = 998244353LL;
    const int maxN = 55;
    Combinatorics comb(maxN, mod);
    PascalTable pascal(maxN, mod);

    assert(comb.nCr(0, 0) == 1);
    assert(pascal.nCr(0, 0) == 1);
    assert(comb.nCr(5, -1) == 0);
    assert(pascal.nCr(5, -1) == 0);
    assert(comb.nCr(5, 6) == 0);
    assert(pascal.nCr(5, 6) == 0);
    assert(comb.nPr(5, 2) == 20);
    assert(comb.nPr(5, 6) == 0);

    for (int n = 0; n <= maxN; n++) {
        for (int r = -1; r <= n + 1; r++) {
            assert(comb.nCr(n, r) == pascal.nCr(n, r));
        }
    }

    // Composite modulus check on PascalTable
    PascalTable compPascal(20, 12);
    assert(compPascal.nCr(6, 3) == 8); // 20 % 12 == 8
    cout << "[PASS] Combinatorics & PascalTable\n";
}

int main() {
    testNumberTheory();
    testSieve();
    testCombinatorics();
    return 0;
}

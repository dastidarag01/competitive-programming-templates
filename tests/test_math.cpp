#include <cassert>
#include <iostream>
#include <random>
#include <sstream>
#include <vector>

using namespace std;

#include "math/combinatorics.hpp"
#include "math/matrix.hpp"
#include "math/modint.hpp"
#include "math/number_theory.hpp"
#include "math/sieve.hpp"

void testModInt() {
    constexpr long long mod = 1000000007LL;
    using Mint = ModInt<mod>;

    // Normalization and basic identities
    assert(Mint().value() == 0);
    assert(Mint(-1).value() == mod - 1);
    assert(Mint(-mod - 5).value() == mod - 5);
    assert(Mint(mod + 7).value() == 7);
    assert((-Mint(0)).value() == 0);
    assert((-Mint(5)).value() == mod - 5);
    assert(Mint(3) == 3);
    assert(Mint(3) != Mint(4));

    // Arithmetic and mixed long long operands
    Mint a(mod - 2), b(5);
    assert((a + b) == 3);
    assert((b - 10) == mod - 5);
    assert((10 - b) == 5);
    assert((2 * b) == 10);
    assert((a + 3) == 1);
    assert((Mint(-3) * 4) == mod - 12);

    // Compound assignment
    Mint c(10);
    c += 5;
    assert(c == 15);
    c -= 20;
    assert(c == mod - 5);
    c *= -2;
    assert(c == 10);
    c /= 2;
    assert(c == 5);

    // Power and inverse
    assert(Mint(0).pow(0) == 1);
    assert(Mint(0).pow(5) == 0);
    assert(Mint(2).pow(0) == 1);
    assert(Mint(2).pow(10) == 1024);
    assert(Mint(-3).pow(5) == -243);
    assert(Mint(2).pow(-1) == Mint(2).inv());
    assert((Mint(7) / Mint(3)) * 3 == 7);
    assert(Mint(7).pow(-3) * Mint(7).pow(3) == 1);

    // MOD == 1 edge case
    assert(ModInt<1>(0).pow(0) == 0);
    assert(ModInt<1>(42) == 0);

    // Stream I/O
    istringstream iss("-12 1000000010");
    Mint x, y;
    iss >> x >> y;
    assert(x == mod - 12);
    assert(y == 3);
    ostringstream oss;
    oss << x << ' ' << y;
    assert(oss.str() == "999999995 3");

    // Randomized stress test against raw 64-bit modular arithmetic
    mt19937_64 rng(606);
    uniform_int_distribution<long long> dist(-1000000000LL, 1000000000LL);
    for (int i = 0; i < 500; i++) {
        long long rawU = dist(rng);
        long long rawV = dist(rng);
        long long u = ((rawU % mod) + mod) % mod;
        long long v = ((rawV % mod) + mod) % mod;

        Mint mu(rawU), mv(rawV);
        assert((mu + mv).value() == (u + v) % mod);
        assert((mu - mv).value() == (u - v + mod) % mod);
        assert((mu * mv).value() == (u * v) % mod);
        if (v != 0) {
            assert((mu / mv).value() == (u * modInv(v, mod)) % mod);
        }
    }
    cout << "[PASS] ModInt\n";
}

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
    assert(modPow(-3, 5, mod) == mod - 243);

    for (long long a = 1; a <= 50; a++) {
        assert((a * modInv(a, mod)) % mod == 1);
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
    constexpr long long mod = 998244353LL;
    const int maxN = 55;
    Combinatorics<mod> comb(maxN);
    PascalTable pascal(maxN, mod);

    assert(comb.nCr(0, 0) == 1);
    assert(pascal.nCr(0, 0) == 1);
    assert(comb.nCr(5, -1) == 0);
    assert(pascal.nCr(5, -1) == 0);
    assert(comb.nCr(5, 6) == 0);
    assert(pascal.nCr(5, 6) == 0);
    assert(comb.nPr(5, 2) == 20);
    assert(comb.nPr(5, 6) == 0);

    // Direct ModInt arithmetic chaining: sum_{r=0}^{n} C(n, r) == 2^n
    for (int n = 0; n <= maxN; n++) {
        ModInt<mod> rowSum(0);
        for (int r = -1; r <= n + 1; r++) {
            assert(comb.nCr(n, r).value() == pascal.nCr(n, r));
            rowSum += comb.nCr(n, r);
        }
        assert(rowSum == ModInt<mod>(2).pow(n));
    }

    // Composite modulus check on PascalTable
    PascalTable compPascal(20, 12);
    assert(compPascal.nCr(6, 3) == 8); // 20 % 12 == 8
    cout << "[PASS] Combinatorics & PascalTable\n";
}

void testMatrix() {
    constexpr long long mod = 1000000007LL;
    using Mat = Matrix<mod>;

    // Non-square multiplication check: (2x3) * (3x2)
    Mat a(2, 3), b(3, 2);
    a[0][0] = 1; a[0][1] = 2; a[0][2] = 3;
    a[1][0] = 4; a[1][1] = 5; a[1][2] = 6;
    b[0][0] = 7; b[0][1] = 8;
    b[1][0] = 9; b[1][1] = 10;
    b[2][0] = 11; b[2][1] = 12;
    Mat prod = a * b;
    assert(prod.rows() == 2 && prod.cols() == 2);
    assert(prod[0][0] == 58 && prod[0][1] == 64);
    assert(prod[1][0] == 139 && prod[1][1] == 154);

    // Addition, subtraction, identity, pow(0)
    Mat id = Mat::identity(2);
    assert(prod.pow(0) == id);
    assert(prod * id == prod);
    assert((prod + id) - id == prod);

    // Fibonacci recurrence via Matrix::pow
    Mat fib(2, 2);
    fib[0][0] = 1; fib[0][1] = 1;
    fib[1][0] = 1; fib[1][1] = 0;
    ModInt<mod> f0 = 0, f1 = 1;
    for (int n = 0; n <= 50; n++) {
        assert(fib.pow(n)[0][1] == f0);
        ModInt<mod> next = f0 + f1;
        f0 = f1;
        f1 = next;
    }
    cout << "[PASS] Matrix\n";
}

int main() {
    testModInt();
    testNumberTheory();
    testSieve();
    testCombinatorics();
    testMatrix();
    return 0;
}

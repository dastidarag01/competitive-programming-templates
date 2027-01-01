#pragma once
#include <cstdlib>

/*
 * Euclidean GCD (always returns non-negative value; gcdLong(0, 0) == 0).
 * Complexity: O(log min(|a|, |b|)).
 * Usage: long long g = gcdLong(a, b);
 */
inline long long gcdLong(long long a, long long b) {
    a = llabs(a);
    b = llabs(b);
    while (b != 0) {
        long long rem = a % b;
        a = b;
        b = rem;
    }
    return a;
}

/*
 * Euler's totient function phi(n): count of integers in [1, n] coprime to n.
 * Complexity: O(sqrt(n)). Returns 0 for n <= 0.
 * Usage: long long p = eulerPhi(n);
 */
inline long long eulerPhi(long long n) {
    if (n <= 0) return 0;
    long long res = n;
    long long temp = n;
    for (long long i = 2; i * i <= temp; i++) {
        if (temp % i == 0) {
            while (temp % i == 0) {
                temp /= i;
            }
            res = res / i * (i - 1);
        }
    }
    if (temp > 1) {
        res = res / temp * (temp - 1);
    }
    return res;
}

/*
 * Binary exponentiation: computes (base^exp) % mod for runtime modulus.
 * Complexity: O(log exp).
 * Notes: modPow(0, 0, mod) == 1 (for mod > 1); returns 0 if mod == 1 or exp < 0.
 * Usage: long long p = modPow(base, exp, mod);
 */
inline long long modPow(long long base, long long exp, long long mod) {
    if (mod == 1 || exp < 0) return 0;
    long long res = 1;
    base %= mod;
    if (base < 0) base += mod;
    while (exp > 0) {
        if (exp & 1LL) res = (res * base) % mod;
        base = (base * base) % mod;
        exp >>= 1;
    }
    return res;
}

/*
 * Modular multiplicative inverse via Fermat's Little Theorem (prime mod, a % mod != 0).
 * Complexity: O(log mod).
 * Usage: long long inv = modInv(a, mod);
 */
inline long long modInv(long long a, long long mod) {
    return modPow(a, mod - 2, mod);
}

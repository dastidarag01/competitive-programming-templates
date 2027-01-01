#pragma once
#include <cstdlib>
#include <utility>

// Euclidean GCD (returns non-negative value)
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

// Euler's totient function phi(n) in O(sqrt(n))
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

inline long long modAdd(long long a, long long b, long long mod) {
    long long res = (a % mod + b % mod) % mod;
    if (res < 0) res += mod;
    return res;
}

inline long long modSub(long long a, long long b, long long mod) {
    long long res = (a % mod - b % mod) % mod;
    if (res < 0) res += mod;
    return res;
}

inline long long modMul(long long a, long long b, long long mod) {
    long long res = ((a % mod) * (b % mod)) % mod;
    if (res < 0) res += mod;
    return res;
}

// Binary exponentiation: computes (base^exp) % mod with modPow(0, 0, mod) == 1 (for mod > 1)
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

// Modular multiplicative inverse using Fermat's Little Theorem (requires prime mod and a % mod != 0)
inline long long modInv(long long a, long long mod) {
    return modPow(a, mod - 2, mod);
}

#pragma once
#include <utility>
#include <vector>

/*
 * Smallest Prime Factor (SPF) sieve for fast primality tests and factorization.
 * Complexity: O(maxN log log maxN) build, O(1) isPrime/spf, O(log x) factorize.
 * Notes: Valid queries are 0 <= x <= maxN (factorize requires 1 <= x <= maxN).
 * Usage:
 *   Sieve sieve(1000000);
 *   bool prime = sieve.isPrime(x);
 *   auto pf = sieve.factorize(x);    // sorted {prime, exponent} pairs
 */
class Sieve {
private:
    int limit;
    vector<int> spf;
    vector<int> primes;

public:
    explicit Sieve(int maxN) : limit(maxN), spf(maxN + 1, 0) {
        if (maxN >= 1) spf[1] = 1;
        for (int i = 2; i <= limit; i++) {
            if (spf[i] == 0) {
                spf[i] = i;
                primes.push_back(i);
                if (1LL * i * i <= limit) {
                    for (int j = i * i; j <= limit; j += i) {
                        if (spf[j] == 0) {
                            spf[j] = i;
                        }
                    }
                }
            }
        }
    }

    bool isPrime(int x) const {
        return x >= 2 && x <= limit && spf[x] == x;
    }

    int smallestPrimeFactor(int x) const {
        return spf[x];
    }

    const vector<int>& primeList() const {
        return primes;
    }

    // Returns sorted list of {prime, exponent} pairs for 1 <= x <= limit
    vector<pair<int, int>> factorize(int x) const {
        vector<pair<int, int>> factors;
        while (x > 1) {
            int p = spf[x];
            int exp = 0;
            while (x % p == 0) {
                x /= p;
                exp++;
            }
            factors.push_back({p, exp});
        }
        return factors;
    }
};

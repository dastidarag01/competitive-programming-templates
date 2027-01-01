/*
 * Generic randomized stress tester for finding counterexamples against brute force.
 * Usage:
 *   1. Edit generateArray() to produce random small inputs.
 *   2. Put your slow, obviously-correct logic in bruteForce().
 *   3. Put your candidate solution in fastSolution().
 *   4. Run: g++ -std=c++17 -O2 template/stress_tester.cpp -o stress && ./stress
 */
#if defined(__GNUC__) && !defined(__clang__)
#include <bits/stdc++.h>
#else
#include <algorithm>
#include <chrono>
#include <cstdint>
#include <iostream>
#include <random>
#include <vector>
#endif

using namespace std;

mt19937_64 rng(static_cast<uint64_t>(chrono::steady_clock::now().time_since_epoch().count()));

long long randomLong(long long lo = 0, long long hi = 10) {
    uniform_int_distribution<long long> dist(lo, hi);
    return dist(rng);
}

vector<long long> generateArray(int n, long long lo = 0, long long hi = 10) {
    vector<long long> arr(n);
    for (int i = 0; i < n; i++) {
        arr[i] = randomLong(lo, hi);
    }
    return arr;
}

// Replace with your slow, guaranteed-correct brute-force solution
long long bruteForce(const vector<long long>& arr) {
    long long total = 0;
    for (long long val : arr) {
        total += val;
    }
    return total;
}

// Replace with your optimized candidate solution
long long fastSolution(const vector<long long>& arr) {
    long long total = 0;
    for (long long val : arr) {
        total += val;
    }
    return total;
}

int main() {
    const int iterations = 1000;
    const int n = 10;

    for (int iter = 1; iter <= iterations; iter++) {
        vector<long long> arr = generateArray(n, -100, 100);
        long long expected = bruteForce(arr);
        long long actual = fastSolution(arr);
        if (expected != actual) {
            cout << "Counterexample found on iteration " << iter << ":\n";
            for (int i = 0; i < n; i++) {
                cout << arr[i] << (i + 1 == n ? '\n' : ' ');
            }
            cout << "Expected: " << expected << " | Actual: " << actual << '\n';
            return 1;
        }
    }

    cout << "All " << iterations << " stress test iterations passed.\n";
    return 0;
}

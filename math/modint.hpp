#pragma once
#include <iostream>

/*
 * Compile-time modular integer over [0, MOD - 1] with overloaded operators.
 * Complexity: O(1) add/sub/mul, O(log exp) pow/inv.
 * Notes: inv(), operator/, and negative pow() require prime MOD and non-zero divisor.
 * Usage:
 *   using Mint = ModInt<998244353>;
 *   Mint a = -3, b = 5;
 *   Mint c = (a + b) * Mint(2).pow(10) / b;
 *   cout << c << '\n';
 */
template <long long MOD>
class ModInt {
    static_assert(MOD > 0, "MOD must be positive");

private:
    long long val;

public:
    ModInt(long long v = 0) {
        val = v % MOD;
        if (val < 0) val += MOD;
    }

    long long value() const {
        return val;
    }

    ModInt operator-() const {
        return ModInt(val == 0 ? 0 : MOD - val);
    }

    ModInt& operator+=(const ModInt& other) {
        val += other.val;
        if (val >= MOD) val -= MOD;
        return *this;
    }

    ModInt& operator-=(const ModInt& other) {
        val -= other.val;
        if (val < 0) val += MOD;
        return *this;
    }

    ModInt& operator*=(const ModInt& other) {
        val = (val * other.val) % MOD;
        return *this;
    }

    // Binary exponentiation: supports exp == 0 (0^0 == 1 % MOD) and negative exp (prime MOD)
    ModInt pow(long long exp) const {
        if (exp < 0) return inv().pow(-exp);
        ModInt res(1);
        ModInt base = *this;
        while (exp > 0) {
            if (exp & 1LL) res *= base;
            base *= base;
            exp >>= 1;
        }
        return res;
    }

    // Modular multiplicative inverse via Fermat's Little Theorem (requires prime MOD and val != 0)
    ModInt inv() const {
        return pow(MOD - 2);
    }

    ModInt& operator/=(const ModInt& other) {
        return *this *= other.inv();
    }

    friend ModInt operator+(ModInt left, const ModInt& right) {
        return left += right;
    }

    friend ModInt operator-(ModInt left, const ModInt& right) {
        return left -= right;
    }

    friend ModInt operator*(ModInt left, const ModInt& right) {
        return left *= right;
    }

    friend ModInt operator/(ModInt left, const ModInt& right) {
        return left /= right;
    }

    friend bool operator==(const ModInt& left, const ModInt& right) {
        return left.val == right.val;
    }

    friend bool operator!=(const ModInt& left, const ModInt& right) {
        return left.val != right.val;
    }

    friend ostream& operator<<(ostream& os, const ModInt& x) {
        return os << x.val;
    }

    friend istream& operator>>(istream& is, ModInt& x) {
        long long raw = 0;
        if (is >> raw) {
            x = ModInt(raw);
        }
        return is;
    }
};

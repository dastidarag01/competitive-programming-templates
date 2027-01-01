#pragma once
#include <vector>
#include "math/modint.hpp"

// Dense matrix over ModInt<MOD> with binary exponentiation
template <long long MOD>
class Matrix {
private:
    int r, c;
    vector<vector<ModInt<MOD>>> mat;

public:
    Matrix(int rows, int cols, ModInt<MOD> fillVal = 0)
        : r(rows), c(cols), mat(rows, vector<ModInt<MOD>>(cols, fillVal)) {}

    static Matrix identity(int size) {
        Matrix id(size, size, 0);
        for (int i = 0; i < size; i++) {
            id.mat[i][i] = 1;
        }
        return id;
    }

    int rows() const {
        return r;
    }

    int cols() const {
        return c;
    }

    vector<ModInt<MOD>>& operator[](int row) {
        return mat[row];
    }

    const vector<ModInt<MOD>>& operator[](int row) const {
        return mat[row];
    }

    Matrix operator+(const Matrix& other) const {
        Matrix res(r, c, 0);
        for (int i = 0; i < r; i++) {
            for (int j = 0; j < c; j++) {
                res.mat[i][j] = mat[i][j] + other.mat[i][j];
            }
        }
        return res;
    }

    Matrix operator-(const Matrix& other) const {
        Matrix res(r, c, 0);
        for (int i = 0; i < r; i++) {
            for (int j = 0; j < c; j++) {
                res.mat[i][j] = mat[i][j] - other.mat[i][j];
            }
        }
        return res;
    }

    Matrix operator*(const Matrix& other) const {
        Matrix res(r, other.c, 0);
        for (int i = 0; i < r; i++) {
            for (int k = 0; k < c; k++) {
                if (mat[i][k] == 0) continue;
                for (int j = 0; j < other.c; j++) {
                    res.mat[i][j] += mat[i][k] * other.mat[k][j];
                }
            }
        }
        return res;
    }

    // Binary exponentiation for square matrices (exp >= 0)
    Matrix pow(long long exp) const {
        Matrix res = identity(r);
        Matrix base = *this;
        while (exp > 0) {
            if (exp & 1LL) res = res * base;
            base = base * base;
            exp >>= 1;
        }
        return res;
    }

    friend bool operator==(const Matrix& left, const Matrix& right) {
        return left.r == right.r && left.c == right.c && left.mat == right.mat;
    }
};

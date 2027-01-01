#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <vector>

using namespace std;

#include "data_structures/segtree/lazy_segtree_chmax.hpp"
#include "data_structures/segtree/lazy_segtree_min.hpp"
#include "data_structures/segtree/lazy_segtree_point.hpp"
#include "data_structures/segtree/lazy_segtree_sum.hpp"
#include "data_structures/segtree/segtree_max_subarray.hpp"
#include "data_structures/segtree/segtree_point.hpp"

void testSegTreePoint() {
    mt19937 rng(1);
    uniform_int_distribution<long long> valDist(-1000, 1000);
    const int n = 35;
    vector<long long> arr(n);
    for (int i = 0; i < n; i++) arr[i] = valDist(rng);

    SegTreePoint st(arr);
    for (int step = 0; step < 300; step++) {
        if (rng() % 2 == 0) {
            int idx = static_cast<int>(rng() % n);
            long long val = valDist(rng);
            arr[idx] = val;
            st.update(idx, val);
        } else {
            int l = static_cast<int>(rng() % n);
            int r = static_cast<int>(rng() % n);
            if (l > r) swap(l, r);
            long long expected = arr[l];
            for (int i = l + 1; i <= r; i++) expected = min(expected, arr[i]);
            assert(st.query(l, r).val == expected);
        }
    }
    cout << "[PASS] SegTreePoint\n";
}

void testSegTreeMaxSubarray() {
    mt19937 rng(2);
    uniform_int_distribution<long long> valDist(-500, 500);
    auto bruteMaxSub = [](const vector<long long>& arr, int l, int r) {
        long long best = arr[l];
        long long cur = arr[l];
        for (int i = l + 1; i <= r; i++) {
            cur = max(arr[i], cur + arr[i]);
            best = max(best, cur);
        }
        return best;
    };

    // Explicitly test all-negative array with partial merges
    vector<long long> negArr = {-10, -3, -25, -1, -7, -2, -100, -4};
    SegTreeMaxSubarray negSt(negArr);
    for (int l = 0; l < static_cast<int>(negArr.size()); l++) {
        for (int r = l; r < static_cast<int>(negArr.size()); r++) {
            auto node = negSt.query(l, r);
            assert(!node.empty);
            assert(node.best == bruteMaxSub(negArr, l, r));
        }
    }

    const int n = 30;
    vector<long long> arr(n);
    for (int i = 0; i < n; i++) arr[i] = valDist(rng);
    SegTreeMaxSubarray st(arr);

    for (int step = 0; step < 300; step++) {
        if (rng() % 2 == 0) {
            int idx = static_cast<int>(rng() % n);
            long long val = valDist(rng);
            arr[idx] = val;
            st.update(idx, val);
        } else {
            int l = static_cast<int>(rng() % n);
            int r = static_cast<int>(rng() % n);
            if (l > r) swap(l, r);
            assert(st.query(l, r).best == bruteMaxSub(arr, l, r));
        }
    }
    cout << "[PASS] SegTreeMaxSubarray\n";
}

void testLazySegTreePoint() {
    mt19937 rng(3);
    uniform_int_distribution<long long> valDist(-200, 200);
    const int n = 35;
    vector<long long> arr(n);
    for (int i = 0; i < n; i++) arr[i] = valDist(rng);

    LazySegTreePoint st(arr);
    for (int step = 0; step < 300; step++) {
        if (rng() % 2 == 0) {
            int l = static_cast<int>(rng() % n);
            int r = static_cast<int>(rng() % n);
            if (l > r) swap(l, r);
            long long val = valDist(rng);
            for (int i = l; i <= r; i++) arr[i] += val;
            st.update(l, r, val);
        } else {
            int idx = static_cast<int>(rng() % n);
            assert(st.query(idx) == arr[idx]);
        }
    }
    cout << "[PASS] LazySegTreePoint\n";
}

void testLazySegTreeMin() {
    mt19937 rng(4);
    uniform_int_distribution<long long> valDist(-200, 200);
    const int n = 35;
    vector<long long> arr(n);
    for (int i = 0; i < n; i++) arr[i] = valDist(rng);

    LazySegTreeMin st(arr);
    for (int step = 0; step < 300; step++) {
        int l = static_cast<int>(rng() % n);
        int r = static_cast<int>(rng() % n);
        if (l > r) swap(l, r);
        if (rng() % 2 == 0) {
            long long val = valDist(rng);
            for (int i = l; i <= r; i++) arr[i] += val;
            st.update(l, r, val);
        } else {
            long long expected = arr[l];
            for (int i = l + 1; i <= r; i++) expected = min(expected, arr[i]);
            assert(st.query(l, r) == expected);
        }
    }
    cout << "[PASS] LazySegTreeMin\n";
}

void testLazySegTreeSum() {
    mt19937 rng(5);
    uniform_int_distribution<long long> valDist(-200, 200);
    const int n = 35;
    vector<long long> arr(n);
    for (int i = 0; i < n; i++) arr[i] = valDist(rng);

    LazySegTreeSum st(arr);
    for (int step = 0; step < 300; step++) {
        int l = static_cast<int>(rng() % n);
        int r = static_cast<int>(rng() % n);
        if (l > r) swap(l, r);
        if (rng() % 2 == 0) {
            long long val = valDist(rng);
            for (int i = l; i <= r; i++) arr[i] += val;
            st.update(l, r, val);
        } else {
            long long expected = 0;
            for (int i = l; i <= r; i++) expected += arr[i];
            assert(st.query(l, r) == expected);
        }
    }
    cout << "[PASS] LazySegTreeSum\n";
}

void testLazySegTreeChmax() {
    mt19937 rng(6);
    uniform_int_distribution<long long> valDist(-500, 500);
    auto better = [](const LazySegTreeChmax::Node& a, const LazySegTreeChmax::Node& b) {
        if (a.val != b.val) return (a.val > b.val) ? a : b;
        return (a.id >= b.id) ? a : b;
    };

    const int n = 30;
    vector<LazySegTreeChmax::Node> arr(n);
    for (int i = 0; i < n; i++) arr[i] = LazySegTreeChmax::Node(valDist(rng), i);

    LazySegTreeChmax st(arr);

    // Check initial values are properly built (regression check for missing build() bug)
    for (int i = 0; i < n; i++) {
        auto got = st.query(i, i);
        assert(got.val == arr[i].val && got.id == arr[i].id);
    }

    int nextId = n;
    for (int step = 0; step < 300; step++) {
        int l = static_cast<int>(rng() % n);
        int r = static_cast<int>(rng() % n);
        if (l > r) swap(l, r);
        if (rng() % 2 == 0) {
            LazySegTreeChmax::Node upd(valDist(rng), nextId++);
            for (int i = l; i <= r; i++) arr[i] = better(arr[i], upd);
            st.update(l, r, upd);
        } else {
            LazySegTreeChmax::Node expected = arr[l];
            for (int i = l + 1; i <= r; i++) expected = better(expected, arr[i]);
            auto got = st.query(l, r);
            assert(got.val == expected.val && got.id == expected.id);
        }
    }
    cout << "[PASS] LazySegTreeChmax\n";
}

int main() {
    testSegTreePoint();
    testSegTreeMaxSubarray();
    testLazySegTreePoint();
    testLazySegTreeMin();
    testLazySegTreeSum();
    testLazySegTreeChmax();
    return 0;
}

#include <cassert>
#include <iostream>
#include <limits>
#include <set>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

#include "template/utils.hpp"

void testRNG() {
    RNG rng(12345);
    for (int i = 0; i < 200; i++) {
        long long x = rng.randomLong(-50, 50);
        assert(x >= -50 && x <= 50);
        int y = rng.randomInt(3, 9);
        assert(y >= 3 && y <= 9);
    }
    cout << "[PASS] RNG\n";
}

void testInt128IO() {
#ifdef __SIZEOF_INT128__
    auto roundTrip = [](const string& input, const string& expected) {
        istringstream iss(input);
        __int128 val = 0;
        iss >> val;
        ostringstream oss;
        oss << val;
        assert(oss.str() == expected);
    };

    roundTrip("0", "0");
    roundTrip("42", "42");
    roundTrip("+12345", "12345");
    roundTrip("-98765", "-98765");
    roundTrip("123456789012345678901234567890", "123456789012345678901234567890");
    roundTrip("-170141183460469231731687303715884105728", "-170141183460469231731687303715884105728");
    roundTrip("170141183460469231731687303715884105727", "170141183460469231731687303715884105727");
#endif
    cout << "[PASS] __int128 I/O\n";
}

void testUtils() {
    vector<long long> vals = {100, -5, 42, -5, 100, 0, 42};
    vector<long long> coords = compressCoords(vals);
    assert(coords == (vector<long long>{-5, 0, 42, 100}));
    assert(compressedIndex(coords, -5) == 0);
    assert(compressedIndex(coords, 0) == 1);
    assert(compressedIndex(coords, 42) == 2);
    assert(compressedIndex(coords, 100) == 3);

    unordered_map<long long, int, SplitMixHash> safeMap;
    for (int i = 0; i < 100; i++) {
        safeMap[i * 1000003LL] = i;
    }
    for (int i = 0; i < 100; i++) {
        assert(safeMap[i * 1000003LL] == i);
    }

    set<string, StringLengthCmp> ordered = {"pear", "a", "fig", "ab", "banana"};
    vector<string> got(ordered.begin(), ordered.end());
    assert(got == (vector<string>{"a", "ab", "fig", "pear", "banana"}));
    cout << "[PASS] compressCoords, SplitMixHash, StringLengthCmp\n";
}

int main() {
    testRNG();
    testInt128IO();
    testUtils();
    return 0;
}

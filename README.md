# Competitive Programming Templates

A modular, **macro-agnostic** C++17 library of data structures and algorithms for algorithmic competitions.

## Conventions

- **0-based indexing** uniformly across every data structure and algorithm (`[0, n - 1]`).
- **Class-based encapsulation** for stateful structures (`private` state/recursive helpers, clean `public` APIs) with `PascalCase` classes and `camelCase` methods/variables.
- **Zero macro dependencies** in every `.hpp` module — each header includes its required standard C++ headers and assumes `using namespace std;` from the caller for concise copy-paste ergonomics.
- **Portable & warning-clean** (`-std=c++17 -O2 -Wall -Wextra -Wshadow`, tested under ASan and UBSan).

## Catalog

### Starter Templates & Utilities (`template/`)
| File | Description | Notes |
| :--- | :--- | :--- |
| [base.cpp](template/base.cpp) | Macro-free contest starter, fast I/O, interactive `ask()` with `flush`, `#ifdef LOCAL` `trace(...)` | Portable GCC/Clang includes |
| [stress_tester.cpp](template/stress_tester.cpp) | Generic randomized brute-force checker harness | Replace `bruteForce` / `fastSolution` |
| [utils.hpp](template/utils.hpp) | `RNG`, safe `__int128` stream I/O, `compressCoords`, `SplitMixHash`, `StringLengthCmp`, PBDS reference | Header-only |

### Data Structures (`data_structures/`)
| File | Symbol | Complexity | Description |
| :--- | :--- | :--- | :--- |
| [dsu.hpp](data_structures/dsu.hpp) | `DSU` | Amortized `O(alpha(n))` | Path compression + union by size, `componentCount()` |
| [fenwick_tree.hpp](data_structures/fenwick_tree.hpp) | `FenwickTree` | `O(n)` build, `O(log n)` op | Prefix/range sum + `kth()` binary lifting |
| [sparse_table.hpp](data_structures/sparse_table.hpp) | `SparseTable` | `O(n log n)` build, `O(1)` / `O(log n)` | `queryIdempotent()` and `queryAssociative()` |
| [binary_trie.hpp](data_structures/binary_trie.hpp) | `BinaryTrie` | `O(maxBits)` per op | Dynamic vector-backed trie: `insert`, `erase`, `countXorGreater`, `maxXor`, `minXor` |

### Segment Trees (`data_structures/segtree/`)
| File | Symbol | Complexity | Description |
| :--- | :--- | :--- | :--- |
| [segtree_point.hpp](data_structures/segtree/segtree_point.hpp) | `SegTreePoint` | `O(log n)` | Point assignment, range minimum query |
| [segtree_max_subarray.hpp](data_structures/segtree/segtree_max_subarray.hpp) | `SegTreeMaxSubarray` | `O(log n)` | Point assignment, maximum non-empty subarray sum |
| [lazy_segtree_point.hpp](data_structures/segtree/lazy_segtree_point.hpp) | `LazySegTreePoint` | `O(log n)` | Range add, point query |
| [lazy_segtree_min.hpp](data_structures/segtree/lazy_segtree_min.hpp) | `LazySegTreeMin` | `O(log n)` | Range add, range minimum query |
| [lazy_segtree_sum.hpp](data_structures/segtree/lazy_segtree_sum.hpp) | `LazySegTreeSum` | `O(log n)` | Range add, range sum query |
| [lazy_segtree_chmax.hpp](data_structures/segtree/lazy_segtree_chmax.hpp) | `LazySegTreeChmax` | `O(log n)` | Range `chmax` update, range max query with ID tracking |

### Graphs (`graph/`)
| File | Symbol | Complexity | Description |
| :--- | :--- | :--- | :--- |
| [traversal.hpp](graph/traversal.hpp) | `dfs`, `bfs` | `O(V + E)` | Standard traversal and unweighted shortest paths |
| [dijkstra.hpp](graph/dijkstra.hpp) | `dijkstra` | `O((V + E) log V)` | Non-negative weighted shortest paths via min-heap |
| [grid_bfs.hpp](graph/grid_bfs.hpp) | `gridBfs` | `O(R * C)` | 4-directional grid BFS with optional obstacle map |
| [tarjan_scc.hpp](graph/tarjan_scc.hpp) | `TarjanSCC` | `O(V + E)` | SCCs in topological order + `condensationGraph()` |

### Trees (`tree/`)
| File | Symbol | Complexity | Description |
| :--- | :--- | :--- | :--- |
| [lca.hpp](tree/lca.hpp) | `LCA` | `O(n log n)` build, `O(log n)` query | Binary lifting: `lca`, `dist`, `isAncestor`, `kthAncestor` |
| [diameter.hpp](tree/diameter.hpp) | `treeDiameter` | `O(n)` | Edge length of longest simple path |

### Math & Number Theory (`math/`)
| File | Symbol | Complexity | Description |
| :--- | :--- | :--- | :--- |
| [modint.hpp](math/modint.hpp) | `ModInt<MOD>` | `O(1)` op, `O(log exp)` `pow`/`inv` | Compile-time modular integer with overloaded operators and stream I/O |
| [number_theory.hpp](math/number_theory.hpp) | `gcdLong`, `eulerPhi`, `modPow`, `modInv` | `O(log n)` / `O(sqrt(n))` | GCD, Euler's totient, standalone binary exponentiation & Fermat inverse |
| [sieve.hpp](math/sieve.hpp) | `Sieve` | `O(n log log n)` build, `O(log x)` factor | Smallest prime factor sieve + prime factorization |
| [combinatorics.hpp](math/combinatorics.hpp) | `Combinatorics<MOD>`, `PascalTable` | `O(1)` query | `ModInt<MOD>` `nCr`/`nPr` (prime mod) & runtime-mod Pascal table |

### Strings (`string/`)
| File | Symbol | Complexity | Description |
| :--- | :--- | :--- | :--- |
| [prefix_function.hpp](string/prefix_function.hpp) | `prefixFunction` | `O(n)` | KMP prefix function |
| [z_function.hpp](string/z_function.hpp) | `zFunction` | `O(n)` | Z-algorithm prefix match lengths |

## Running Tests

Requires `clang++` (or pass `CXX=g++`) with C++17 support:

```bash
make test
```

This compiles and executes every suite in `tests/` with `-Wall -Wextra -Wshadow -fsanitize=address,undefined` and compile-checks the standalone templates in `template/`. Run `make clean` to remove build artifacts.

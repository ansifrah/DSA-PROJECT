# E-Commerce Simulation Engine

A terminal-based C++17 team project demonstrating data structures and algorithms through an in-memory shopping system. The application starts with 50 sample products and provides separate customer and administrator menus.

## Features and architecture

| Component | Implementation |
| --- | --- |
| Product ID lookup | Custom chained hash table with rehashing |
| Product-name search | Trie-based prefix search |
| Catalog sorting | Randomized three-way quicksort |
| Price-range search | Binary search on sorted product data |
| Shopping cart | Linked list with undo/redo operations |
| Order processing | Normal and priority order queues |
| Inventory | Stock checks and product addition, removal and updates |

```text
Customer / Admin CLI (main.cpp)
    |-- Product catalog: Hash/, Trie/, VectPro/
    |-- Cart: Cart.hpp
    |-- Orders: OrderManager.h
```

## Build and run

Requires a C++17 compiler (GCC/g++) and Make. Run from the repository root:

```bash
make
```

Windows PowerShell: ` .\product.exe ` (without surrounding spaces).
Linux/macOS: `./product.exe` (the Makefile uses the .exe filename on all platforms).

The existing clean target uses Windows cmd; on Unix-like systems remove the generated executable manually.

## Example customer workflow

1. Choose role 2 (Customer).
2. Select option 2 and enter product ID 1001 to search for USB Cable.
3. Select option 3 and enter a product-name prefix.
4. Select option 15 and enter minimum and maximum prices.
5. Add a product to the cart (option 10), view the cart (12), or undo/redo (13/14).
6. Place a normal or express order, or exit with 0.

## Algorithm complexity

| Operation | Expected cost |
| --- | --- |
| Hash lookup | Average O(1), worst O(n) |
| Trie prefix traversal | O(L), plus enumerating matches |
| Randomized quicksort | Expected O(n log n), worst O(n²) |
| Binary search on sorted data | O(log n), plus O(k) to return k matches |

L is the prefix length. Sorting cost must also be included when a query sorts the catalog first. These are algorithmic bounds, not measured benchmarks.

## My contributions — Ashhar Bashar Ansari

Implemented the product-search and sorting modules: hash-based product ID lookup, trie-based name-prefix search, randomized quicksort and binary-search price queries. Cart and order management are collaborative team features.

## Limitations and future work

This is an educational in-memory simulation, not a production e-commerce service. Data is not persisted and role authentication is a demonstration only. Future work includes automated tests for collisions, rehashing and boundary cases, portable build cleanup, and reproducible benchmarks.

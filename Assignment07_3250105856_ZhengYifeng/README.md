# Assignment 007 — Weighted LRU Cache

- Name: Zheng Yifeng
- Student ID: 3250105856
- Language: C++ (C++17)

## Files

| File | Purpose |
| --- | --- |
| `assign07-weighted_lru_cache_student/src/lru_cache.h` | `LRUCache<Key, Value>` class template |
| `assign07-weighted_lru_cache_student/test/test_student.cpp` | Tests with fixed inputs |
| `assign07-weighted_lru_cache_student/test/test_util.hpp` | Linear-search reference model and differential test runner |
| `assign07-weighted_lru_cache_student/Makefile`, `CMakeLists.txt` | Build configurations |
| `report/Assignment07_3250105856_ZhengYifeng.pdf` | Program report with design, test cases, and results |

## Environment

Ubuntu 24.04.4 LTS on WSL2, g++ 13.3.0, GNU Make 4.3. Built with `-std=c++17 -O2 -Wall -Wextra -pedantic`.

## Build and Run

Run from `assign07-weighted_lru_cache_student/`:

```bash
make clean && make student
```

The program needs no keyboard input or data files. It runs six unit-test groups and two 12,000-operation differential tests against a linear-search reference model, then prints `All 93807 checks passed.`

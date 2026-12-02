# Assignment 007 Weighted LRU Cache with Dynamic Capacity

Score 60

Author OOP Group

Institution Zhejiang University

## 1. Background

LRU (Least Recently Used) is a common cache eviction policy: when capacity is insufficient, the record that has not been used for the longest time is evicted first. Similar ideas appear in operating system page tables, database caches, HTTP caches, and many other settings.

In this assignment you will implement a more practical weighted LRU cache. Each record consists of a key, a value, and a weight. The weight is provided by the caller and can represent the number of bytes the record occupies or some other resource cost. The cache capacity limits the sum of the weights of all records, so a single insert, update, or capacity reduction may evict several records in a row.

A successful read, insert, or update of a record counts as one use, and that record immediately becomes the most recently used record.

## 2. What you need to implement

Implement the class template `LRUCache<Key, Value>` in `src/lru_cache.h`:

```cpp
#include <cstddef>

template <class Key, class Value>
class LRUCache {
public:
    explicit LRUCache(std::size_t capacity);

    const Value* get(const Key& key);
    bool put(const Key& key, const Value& value, std::size_t weight);
    bool erase(const Key& key);

    void set_capacity(std::size_t capacity);
    std::size_t capacity() const noexcept;
    std::size_t total_weight() const noexcept;
    std::size_t size() const noexcept;
    void clear() noexcept;
};
```

## 3. Functional requirements

| Interface | Behavior |
|---|---|
| `LRUCache(capacity)` | Creates an empty cache and sets its initial capacity. |
| `get(key)` | If the key exists, returns a pointer to the corresponding value and marks the record as most recently used. If the key does not exist, returns `nullptr` and leaves the cache order unchanged. |
| `put(key, value, weight)` | If `weight` is 0 or exceeds the current capacity, returns `false` and leaves the cache contents, total weight, and usage order unchanged. Otherwise inserts or updates the record according to the rules below and returns `true` on success. |
| `erase(key)` | If the key exists, removes the record, subtracts its weight, and returns `true`. If the key does not exist, returns `false`. The relative order of the remaining records is unchanged. |
| `set_capacity(capacity)` | Sets a new capacity. If the current total weight exceeds the new capacity, evicts records one by one in LRU order until the total weight satisfies the limit. The relative order of the retained records is unchanged. |
| `capacity()` | Returns the current capacity. |
| `total_weight()` | Returns the sum of the weights of all current records. |
| `size()` | Returns the number of records currently stored. |
| `clear()` | Removes all records, resets the record count and total weight to 0, and keeps the current capacity. |

### Insertion and update rules

- **Insert a new key.** Mark the new record as most recently used. If capacity is insufficient, evict records from the existing ones one by one in LRU order until the new record fits.
- **Update an existing key.** Replace the original record with the new value and new weight, and mark it as most recently used. When checking capacity, first subtract the record's old weight from the total weight. If space still needs to be freed, evict records from the remaining ones one by one in LRU order. The record being updated must be kept.
- **Capacity 0.** The cache stays empty and every `put` request returns `false`. You can later enlarge the capacity with `set_capacity` and insert records again.

The pointer returned by `get` points to a value stored inside the cache. The caller should read that value before the next call to any interface that may modify the cache.

### Example

The initial capacity is 10. Records in the table are ordered from most recently used to least recently used, with weights in parentheses.

| Operation | Result | Records in the cache | Total weight |
|---|---|---|---:|
| `put("A", 10, 3)` | Insert A | A(3) | 3 |
| `put("B", 20, 3)` | Insert B | B(3), A(3) | 6 |
| `put("C", 30, 3)` | Insert C | C(3), B(3), A(3) | 9 |
| `get("A")` | Returns a pointer to 10 | A(3), C(3), B(3) | 9 |
| `put("D", 40, 6)` | Evicts B, then C | D(6), A(3) | 9 |
| `put("A", 11, 5)` | Updates A, evicts D | A(5) | 5 |
| `put("A", 12, 11)` | Returns `false`; A's value is still 11 | A(5) | 5 |
| `set_capacity(4)` | Evicts A | empty | 0 |

## 4. Implementation and efficiency requirements

- You may use the C++ standard library and choose your own data structures and implementation approach. `Key` must support hashing, equality comparison, and copy construction. `Value` must support copy construction and copy assignment.
- Measured in terms of the number of records in the cache, `get` and `erase` should have $O(1)$ average time complexity. `put` and `set_capacity` should have $O(1+k)$ average time complexity, where $k$ is the number of records actually evicted by that operation. `capacity()`, `total_weight()`, and `size()` should have $O(1)$ time complexity.
- After every public operation, the total weight must equal the sum of the current records' weights and must not exceed the current capacity. Capacity and weight are represented with `std::size_t`; avoid integer overflow when checking the remaining capacity.
- You may explicitly disable copying and moving of cache objects. Manage resources and object lifetimes correctly.
- **As long as correctness is guaranteed, try to improve running efficiency as much as possible.** Evaluation will use a unified sequence of operations and examine behavior under frequent read hits, updates of existing keys, consecutive evictions, and capacity changes.

### Implementation hints

A good approach is to store records in a `std::list` (front = most recently used, back = least recently used) and use `std::unordered_map<Key, std::list<...>::iterator>` to map keys to list nodes:

- `get` and `erase` first locate the record with the hash table in $O(1)$ average time, then adjust the order with `list::splice` / `list::erase`;
- When inserting a new key, add it to the front with `emplace_front`; when updating an existing key, first `splice` it to the front, then change its value and weight;
- When space must be freed, pop records from `list::back()` until the total weight does not exceed the capacity.

## 5. Testing

`test/test_student.cpp` is the student self-test suite. It covers access order, weighted insertion and update, invalid weights, dynamic capacity, and fixed-seed differential tests with at least 10,000 operations for two key/value types, among other scenarios.

After finishing `src/lru_cache.h`, run:

```bash
make student
```

You can also use CMake:

```bash
mkdir -p build && cd build
cmake ..
cmake --build .
ctest --output-on-failure
```

Make sure your implementation passes `make student`. You may add your own test cases on top of `test/test_student.cpp`.

Grading is performed by TAs with a unified grading test program; students do not need to run the grading tests themselves.

## 6. Grading

| Item | Points |
|---|---:|
| Interface behavior, weighted eviction, capacity adjustment, and boundary conditions | 30 |
| Data structure design, time complexity, and running efficiency | 15 |
| Test coverage and result verification | 10 |
| Code readability and comment quality | 5 |
| **Total** | **60** |

## 7. Submission

Package the following files into a `.zip` archive:

- `lru_cache.h`, the complete implementation of the `LRUCache` class template (corresponding to `src/lru_cache.h`).
- `test.cpp`, test code containing a `main` function (you may use the provided `test/test_student.cpp`).
- `Makefile` or `CMakeLists.txt`, used to compile the test program.

Do not submit build artifacts such as the `build/` directory.

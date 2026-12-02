#ifdef LRU_CACHE_USE_ANSWER
#include "src/lru_cache_ans.h"
#else
#include "src/lru_cache.h"
#endif

#include "test_util.hpp"

#include <cstddef>
#include <iostream>
#include <random>
#include <string>

namespace {

void test_example() {
    LRUCache<std::string, int> c(10);
    CHECK(c.capacity() == 10 && c.size() == 0 && c.total_weight() == 0);

    CHECK(c.put("A", 10, 3));
    CHECK(c.put("B", 20, 3));
    CHECK(c.put("C", 30, 3));
    CHECK(c.size() == 3 && c.total_weight() == 9);

    const int* p = c.get("A");
    CHECK(p != nullptr && *p == 10);

    CHECK(c.put("D", 40, 6));
    CHECK(c.size() == 2 && c.total_weight() == 9);
    CHECK(c.get("B") == nullptr);
    CHECK(c.get("C") == nullptr);

    p = c.get("A");
    CHECK(p != nullptr && *p == 10);
    p = c.get("D");
    CHECK(p != nullptr && *p == 40);

    CHECK(c.put("A", 11, 5));
    CHECK(c.size() == 1 && c.total_weight() == 5);
    p = c.get("A");
    CHECK(p != nullptr && *p == 11);

    CHECK(!c.put("A", 12, 11));
    p = c.get("A");
    CHECK(p != nullptr && *p == 11);
    CHECK(c.total_weight() == 5);

    c.set_capacity(4);
    CHECK(c.size() == 0 && c.total_weight() == 0 && c.capacity() == 4);
}

void test_order_and_erase() {
    LRUCache<int, int> c(3);
    CHECK(c.put(1, 10, 1));
    CHECK(c.put(2, 20, 1));
    CHECK(c.put(3, 30, 1));  // order 3,2,1

    CHECK(c.get(9) == nullptr);  // a miss does not change the order
    CHECK(c.put(4, 40, 1));      // evict 1
    CHECK(c.get(1) == nullptr);

    const int* p = c.get(4);
    CHECK(p != nullptr && *p == 40);
    p = c.get(2);
    CHECK(p != nullptr && *p == 20);  // 2,4,3

    CHECK(c.erase(4));
    CHECK(!c.erase(4));
    CHECK(c.put(5, 50, 1));  // 5,2,3
    p = c.get(3);
    CHECK(p != nullptr && *p == 30);  // 3,5,2

    CHECK(c.put(6, 60, 1));  // evict 2, leaving 6,3,5
    CHECK(c.get(2) == nullptr);
    p = c.get(6);
    CHECK(p != nullptr && *p == 60);
    p = c.get(5);
    CHECK(p != nullptr && *p == 50);
}

void test_weighted_update() {
    LRUCache<int, int> c(10);
    CHECK(c.put(1, 10, 5));
    CHECK(c.put(2, 20, 5));
    CHECK(c.put(3, 30, 1));  // evict 1
    CHECK(c.size() == 2 && c.total_weight() == 6);
    CHECK(c.get(1) == nullptr);

    CHECK(c.put(2, 21, 7));  // update 2: weight 5 -> 7, no eviction
    CHECK(c.size() == 2 && c.total_weight() == 8);
    const int* p = c.get(2);
    CHECK(p != nullptr && *p == 21);

    CHECK(c.put(2, 22, 10));  // update 2: weight 7 -> 10, evict 3
    CHECK(c.size() == 1 && c.total_weight() == 10);
    CHECK(c.get(3) == nullptr);
    p = c.get(2);
    CHECK(p != nullptr && *p == 22);

    CHECK(c.put(2, 23, 2));  // decrease the weight
    CHECK(c.size() == 1 && c.total_weight() == 2);

    CHECK(c.put(3, 30, 8));  // 3,2, total weight 10
    CHECK(c.put(4, 40, 1));  // evict 2
    CHECK(c.get(2) == nullptr);
    p = c.get(4);
    CHECK(p != nullptr && *p == 40);
    CHECK(c.size() == 2 && c.total_weight() == 9);
}

void test_invalid_weight() {
    LRUCache<int, int> c(5);
    CHECK(c.put(1, 10, 5));
    CHECK(!c.put(2, 20, 0));   // zero weight
    CHECK(!c.put(2, 20, 6));   // exceeds capacity
    CHECK(c.size() == 1 && c.total_weight() == 5);

    const int* p = c.get(1);
    CHECK(p != nullptr && *p == 10);
    CHECK(c.get(2) == nullptr);
}

void test_dynamic_capacity() {
    LRUCache<int, int> c(10);
    CHECK(c.put(1, 10, 3));
    CHECK(c.put(2, 20, 3));
    CHECK(c.put(3, 30, 3));  // 3,2,1, total weight 9

    c.set_capacity(6);  // evict 1
    CHECK(c.capacity() == 6 && c.size() == 2 && c.total_weight() == 6);
    CHECK(c.get(1) == nullptr);

    c.set_capacity(9);  // no eviction
    CHECK(c.size() == 2 && c.total_weight() == 6);

    c.set_capacity(0);  // evict all
    CHECK(c.size() == 0 && c.total_weight() == 0 && c.capacity() == 0);
    CHECK(!c.put(4, 40, 1));

    c.set_capacity(3);
    CHECK(c.put(4, 40, 2));
    CHECK(c.size() == 1 && c.total_weight() == 2);
    CHECK(c.put(5, 50, 2));  // evict 4
    CHECK(c.get(4) == nullptr);
    const int* p = c.get(5);
    CHECK(p != nullptr && *p == 50);

    c.clear();
    CHECK(c.size() == 0 && c.total_weight() == 0 && c.capacity() == 3);
    CHECK(c.put(6, 60, 3));
    p = c.get(6);
    CHECK(p != nullptr && *p == 60);
}

}  // namespace

int main() {
    test_example();
    test_order_and_erase();
    test_weighted_update();
    test_invalid_weight();
    test_dynamic_capacity();

    std::mt19937 rng(20261201u);

    testutil::run_differential<int, int>(
        rng, 20, 12000,
        [&rng] { return std::uniform_int_distribution<int>(0, 99)(rng); },
        [&rng] { return std::uniform_int_distribution<int>(-1000, 1000)(rng); });

    testutil::run_differential<std::string, std::string>(
        rng, 20, 12000,
        [&rng] {
            return "key" +
                   std::to_string(std::uniform_int_distribution<int>(0, 99)(rng));
        },
        [&rng] {
            return "value" +
                   std::to_string(std::uniform_int_distribution<int>(0, 999)(rng));
        });

    if (testutil::failures == 0) {
        std::cout << "All " << testutil::checks << " checks passed.\n";
        return 0;
    }

    std::cerr << testutil::failures << " of " << testutil::checks
              << " checks failed.\n";
    return 1;
}

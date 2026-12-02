#pragma once

// Shared helpers for both test suites.
// This header must be included after the LRUCache implementation header.

#include <cstddef>
#include <iostream>
#include <list>
#include <random>

#define CHECK(cond)                                                        \
    do {                                                                    \
        ++testutil::checks;                                                 \
        if (!(cond)) {                                                      \
            ++testutil::failures;                                           \
            std::cerr << "CHECK failed at line " << __LINE__ << ": "        \
                      << #cond << '\n';                                     \
        }                                                                   \
    } while (0)

namespace testutil {

inline int failures = 0;
inline int checks = 0;

// A naive reference model implemented with linear search, used for random
// differential testing. It follows the same interface semantics as LRUCache,
// but its lookups are O(n).
template <class Key, class Value>
class RefLRUCache {
public:
    explicit RefLRUCache(std::size_t capacity) : capacity_(capacity) {}

    const Value* get(const Key& key) {
        for (auto it = order_.begin(); it != order_.end(); ++it) {
            if (it->key == key) {
                order_.splice(order_.begin(), order_, it);
                return &order_.begin()->value;
            }
        }
        return nullptr;
    }

    bool put(const Key& key, const Value& value, std::size_t weight) {
        if (weight == 0 || weight > capacity_) {
            return false;
        }

        for (auto it = order_.begin(); it != order_.end(); ++it) {
            if (it->key == key) {
                order_.splice(order_.begin(), order_, it);
                auto& node = order_.front();
                std::size_t others_weight = total_weight_ - node.weight;
                while (others_weight > capacity_ - weight) {
                    others_weight -= order_.back().weight;
                    order_.pop_back();
                }
                node.value = value;
                node.weight = weight;
                total_weight_ = others_weight + weight;
                return true;
            }
        }

        std::size_t others_weight = total_weight_;
        while (others_weight > capacity_ - weight) {
            others_weight -= order_.back().weight;
            order_.pop_back();
        }
        order_.emplace_front(Entry{key, value, weight});
        total_weight_ = others_weight + weight;
        return true;
    }

    bool erase(const Key& key) {
        for (auto it = order_.begin(); it != order_.end(); ++it) {
            if (it->key == key) {
                total_weight_ -= it->weight;
                order_.erase(it);
                return true;
            }
        }
        return false;
    }

    void set_capacity(std::size_t capacity) {
        capacity_ = capacity;
        while (total_weight_ > capacity_) {
            total_weight_ -= order_.back().weight;
            order_.pop_back();
        }
    }

    std::size_t capacity() const noexcept { return capacity_; }
    std::size_t total_weight() const noexcept { return total_weight_; }
    std::size_t size() const noexcept { return order_.size(); }

    void clear() noexcept {
        order_.clear();
        total_weight_ = 0;
    }

private:
    struct Entry {
        Key key;
        Value value;
        std::size_t weight;
    };

    std::size_t capacity_;
    std::size_t total_weight_ = 0;
    std::list<Entry> order_;
};

template <class Key, class Value, class KeyFn, class ValueFn>
void run_differential(std::mt19937& rng,
                      std::size_t initial_capacity,
                      int ops,
                      KeyFn make_key,
                      ValueFn make_value,
                      std::size_t max_weight = 10,
                      std::size_t max_capacity = 30) {
    LRUCache<Key, Value> cache(initial_capacity);
    RefLRUCache<Key, Value> ref(initial_capacity);

    std::uniform_int_distribution<int> op_dist(0, 99);
    std::uniform_int_distribution<std::size_t> weight_dist(0, max_weight);
    std::uniform_int_distribution<std::size_t> cap_dist(0, max_capacity);

    for (int i = 0; i < ops; ++i) {
        Key key = make_key();
        int op = op_dist(rng);

        if (op < 45) {
            Value value = make_value();
            std::size_t weight = weight_dist(rng);
            CHECK(cache.put(key, value, weight) == ref.put(key, value, weight));
        } else if (op < 75) {
            const Value* lhs = cache.get(key);
            const Value* rhs = ref.get(key);
            CHECK((lhs == nullptr) == (rhs == nullptr));
            if (lhs != nullptr && rhs != nullptr) {
                CHECK(*lhs == *rhs);
            }
        } else if (op < 90) {
            CHECK(cache.erase(key) == ref.erase(key));
        } else {
            std::size_t cap = cap_dist(rng);
            cache.set_capacity(cap);
            ref.set_capacity(cap);
        }

        CHECK(cache.capacity() == ref.capacity());
        CHECK(cache.size() == ref.size());
        CHECK(cache.total_weight() == ref.total_weight());
    }
}

}  // namespace testutil

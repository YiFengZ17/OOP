#pragma once

#include <cstddef>

// A weighted LRU cache with dynamic capacity.
//
// Implement a key-value cache ordered from most recently used to least recently used:
//   - The capacity limits the total weight of all records;
//   - A successful read, insert, or update marks that record as most recently used;
//   - When capacity is insufficient, evict records one by one starting from the least recently used.
//
// TODO: Implement all member functions. You may add private members and helper functions.
template <class Key, class Value>
class LRUCache {
public:
    explicit LRUCache(std::size_t capacity) : capacity_(capacity) {
        // TODO: Initialize the internal data structures.
    }

    // If the key exists, return a pointer to its value and mark the record as most recently used;
    // if not, return nullptr and leave the cache order unchanged.
    const Value* get(const Key& key) {
        // TODO
        (void)key;
        return nullptr;
    }

    // Insert or update a record. Return false and leave the cache unchanged if weight is 0
    // or exceeds the current capacity; otherwise insert/update as specified, evict in LRU
    // order when necessary, and return true on success.
    bool put(const Key& key, const Value& value, std::size_t weight) {
        // TODO
        (void)key;
        (void)value;
        (void)weight;
        return false;
    }

    // If the key exists, remove the record, subtract its weight, and return true; otherwise return false.
    bool erase(const Key& key) {
        // TODO
        (void)key;
        return false;
    }

    // Update the capacity; if the total weight exceeds the new capacity, evict records one by one in LRU order.
    void set_capacity(std::size_t capacity) {
        // TODO: Update the capacity and evict records when necessary.
        capacity_ = capacity;
    }

    std::size_t capacity() const noexcept { return capacity_; }
    std::size_t total_weight() const noexcept { return 0; }  // TODO
    std::size_t size() const noexcept { return 0; }          // TODO

    // Remove all records, reset the record count and total weight to 0, and keep the current capacity.
    void clear() noexcept {
        // TODO
    }

    // Disable copying and moving to avoid accidentally sharing internal state.
    LRUCache(const LRUCache&) = delete;
    LRUCache& operator=(const LRUCache&) = delete;
    LRUCache(LRUCache&&) = delete;
    LRUCache& operator=(LRUCache&&) = delete;

private:
    // TODO: A suggested approach is to store records in a std::list (front = most recently used,
    //       back = least recently used) and use a
    //       std::unordered_map<Key, std::list<...>::iterator> to map keys to nodes.
    std::size_t capacity_;
};

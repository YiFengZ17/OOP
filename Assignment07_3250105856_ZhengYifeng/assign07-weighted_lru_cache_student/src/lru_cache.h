#pragma once

#include <cstddef>
#include <list>
#include <unordered_map>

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
    }

    // If the key exists, return a pointer to its value and mark the record as most recently used;
    // if not, return nullptr and leave the cache order unchanged.
    const Value* get(const Key& key) {
        auto map_it = map_.find(key);
        if (map_it != map_.end()) {
            auto list_it = map_it->second;
            // move to front only if it is not already the MRU node
            if (list_it != list_.begin()) {
                list_.splice(list_.begin(), list_, list_it);
            }
            return &list_it->value;
        }
        return nullptr;
    }

    // Insert or update a record. Return false and leave the cache unchanged if weight is 0
    // or exceeds the current capacity; otherwise insert/update as specified, evict in LRU
    // order when necessary, and return true on success.
    bool put(const Key& key, const Value& value, std::size_t weight) {
        if (weight == 0 || weight > capacity_) {
            return false;
        }
        auto map_it = map_.find(key);
        if (map_it != map_.end()) {
            auto list_it = map_it->second;
            // promote first so the updated node will not be evicted later
            if (list_it != list_.begin()) {
                list_.splice(list_.begin(), list_, list_it);
            }
            list_it->value = value;
            // subtract old weight first, then check capacity_ - weight to avoid size_t overflow
            total_weight_ -= list_it->weight;
            evict(capacity_ - weight);
            list_it->weight = weight;
            total_weight_ += weight;
        } else {
            // free enough space first, then insert the new node at front
            evict(capacity_ - weight);
            list_.push_front({key, value, weight});
            map_.emplace(key, list_.begin());
            total_weight_ += weight;
        }
        return true;
    }

    // If the key exists, remove the record, subtract its weight, and return true; otherwise return false.
    bool erase(const Key& key) {
        auto map_it = map_.find(key);
        if (map_it != map_.end()) {
            auto list_it = map_it->second;
            total_weight_ -= list_it->weight;
            map_.erase(map_it);  // better than map_.erase(list_it->key)
            list_.erase(list_it);
            return true;
        }
        return false;
    }

    // Update the capacity; if the total weight exceeds the new capacity, evict records one by one in LRU order.
    void set_capacity(std::size_t capacity) {
        capacity_ = capacity;
        evict(capacity_);
    }

    std::size_t capacity() const noexcept { return capacity_; }
    std::size_t total_weight() const noexcept { return total_weight_; }
    std::size_t size() const noexcept { return list_.size(); }

    // Remove all records, reset the record count and total weight to 0, and keep the current capacity.
    void clear() noexcept {
        list_.clear();
        map_.clear();
        total_weight_ = 0;
    }

    // Disable copying and moving to avoid accidentally sharing internal state.
    LRUCache(const LRUCache&) = delete;
    LRUCache& operator=(const LRUCache&) = delete;
    LRUCache(LRUCache&&) = delete;
    LRUCache& operator=(LRUCache&&) = delete;

private:
    struct Node {
        Key key;
        Value value;
        std::size_t weight;
    };

    // pop LRU nodes from back until total weight fits max_weight
    void evict(std::size_t max_weight) {
        while (total_weight_ > max_weight) {
            const Node& victim = list_.back();
            total_weight_ -= victim.weight;
            map_.erase(victim.key);
            list_.pop_back();  // read victim before pop_back() destroys the node
        }
    }

    std::size_t capacity_;
    std::size_t total_weight_ = 0;
    std::list<Node> list_;
    std::unordered_map<Key, typename std::list<Node>::iterator> map_;
};

#pragma once

// **Small hash tables for the passes** (Setup 1.10.49, compile time): std::map and std::unordered_map allocate a node
// per entry (and MSVC's unordered_map a bucket array even when empty), which in a pass run on every function of a
// unit was much of its time. These keep their entries in one array.
//
//   U64Map<V>          64-bit key to V, open addressing with linear probing; insert, overwrite and find (no erase)
//   ScopedTable<K, V>  a stack of definitions over a hash of chains: define(k, v) hides an earlier k until undo()
//                      takes the latest definition back (the dominator walks of CSE and GVN)

#include <cstddef>
#include <cstdint>
#include <vector>

namespace ir {

inline std::uint64_t mixBits(std::uint64_t h) {
    h ^= h >> 33;
    h *= 0xff51afd7ed558ccdull;
    h ^= h >> 33;
    h *= 0xc4ceb9fe1a85ec53ull;
    h ^= h >> 33;
    return h;
}

template <class V>
class U64Map {
public:
    explicit U64Map(std::size_t expected = 0) { if (expected != 0) rehash(capacityFor(expected)); }
    V *find(std::uint64_t key) {
        if (slots_.empty()) return nullptr;
        const std::size_t mask = slots_.size() - 1;
        for (std::size_t k = static_cast<std::size_t>(mixBits(key)) & mask;; k = (k + 1) & mask) {
            Slot &s = slots_[k];
            if (!s.used) return nullptr;
            if (s.key == key) return &s.value;
        }
    }
    const V *find(std::uint64_t key) const { return const_cast<U64Map *>(this)->find(key); }
    // The entry of key, made with V() when there is none.
    V &operator[](std::uint64_t key) {
        if ((count_ + 1) * 4 > slots_.size() * 3) rehash(slots_.empty() ? 16 : slots_.size() * 2);
        const std::size_t mask = slots_.size() - 1;
        for (std::size_t k = static_cast<std::size_t>(mixBits(key)) & mask;; k = (k + 1) & mask) {
            Slot &s = slots_[k];
            if (!s.used) {
                s.used = true;
                s.key = key;
                s.value = V();
                count_++;
                return s.value;
            }
            if (s.key == key) return s.value;
        }
    }
    std::size_t size() const { return count_; }
    void clear() { for (Slot &s : slots_) s.used = false; count_ = 0; }

private:
    struct Slot {
        std::uint64_t key = 0;
        V value = V();
        bool used = false;
    };
    std::vector<Slot> slots_;
    std::size_t count_ = 0;
    static std::size_t capacityFor(std::size_t n) {
        std::size_t c = 16;
        while (c * 3 < n * 4 + 4) c *= 2;
        return c;
    }
    void rehash(std::size_t n) {
        std::vector<Slot> old;
        old.swap(slots_);
        slots_.assign(n, Slot());
        count_ = 0;
        for (Slot &s : old)
            if (s.used) (*this)[s.key] = s.value;
    }
};

// K needs operator== and a hash given by the caller (define and find take it), so a key type needs no functor.
template <class K, class V>
class ScopedTable {
public:
    explicit ScopedTable(std::size_t expected) {
        std::size_t n = 16;
        while (n < expected) n *= 2;
        heads_.assign(n, -1);
    }
    V *find(const K &k, std::uint64_t hash) {
        for (int at = heads_[static_cast<std::size_t>(hash) & (heads_.size() - 1)]; at >= 0; at = nodes_[static_cast<std::size_t>(at)].next)
            if (nodes_[static_cast<std::size_t>(at)].key == k) return &nodes_[static_cast<std::size_t>(at)].value;
        return nullptr;
    }
    void define(const K &k, std::uint64_t hash, const V &v) {
        const std::size_t b = static_cast<std::size_t>(hash) & (heads_.size() - 1);
        nodes_.push_back(Node{ k, v, heads_[b], static_cast<std::uint32_t>(b) });
        heads_[b] = static_cast<int>(nodes_.size() - 1);
    }
    // How many definitions stand; undo(mark) takes back every one made since.
    std::size_t mark() const { return nodes_.size(); }
    void undo(std::size_t mark) {
        while (nodes_.size() > mark) {
            const Node &n = nodes_.back();
            heads_[n.bucket] = n.next;
            nodes_.pop_back();
        }
    }

private:
    struct Node {
        K key;
        V value;
        int next;
        std::uint32_t bucket;
    };
    std::vector<int> heads_;
    std::vector<Node> nodes_;
};

} // namespace ir

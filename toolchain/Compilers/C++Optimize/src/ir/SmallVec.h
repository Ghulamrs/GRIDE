#pragma once

// **A vector with room for a few elements inside it** (Setup 1.10.49, compile time): the IR's operand, use, target
// and predecessor lists hold one to three elements almost always, and a std::vector for each would be an allocation
// per list - the build and the passes spent much of their time in the heap. This keeps up to N elements in place
// and moves to the heap past that. Only for trivially copyable elements (pointers, Use, indexes). It converts to a
// std::vector where a caller wants a copy of its own.

#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <new>
#include <type_traits>
#include <vector>

namespace ir {

template <class T, unsigned N>
class SmallVec {
    static_assert(std::is_trivially_copyable<T>::value, "SmallVec holds trivially copyable elements");
    static_assert(N > 0, "SmallVec keeps at least one element in place");

public:
    typedef T value_type;
    typedef T *iterator;
    typedef const T *const_iterator;
    typedef std::size_t size_type;

    SmallVec() : data_(local()), size_(0), cap_(N) {}
    SmallVec(const SmallVec &o) : data_(local()), size_(0), cap_(N) { assign(o.begin(), o.end()); }
    SmallVec(SmallVec &&o) noexcept : data_(local()), size_(0), cap_(N) { take(o); }
    ~SmallVec() { release(); }
    SmallVec &operator=(const SmallVec &o) {
        if (this != &o) assign(o.begin(), o.end());
        return *this;
    }
    SmallVec &operator=(SmallVec &&o) noexcept {
        if (this != &o) { release(); data_ = local(); size_ = 0; cap_ = N; take(o); }
        return *this;
    }

    iterator begin() { return data_; }
    iterator end() { return data_ + size_; }
    const_iterator begin() const { return data_; }
    const_iterator end() const { return data_ + size_; }
    T *data() { return data_; }
    const T *data() const { return data_; }
    std::size_t size() const { return size_; }
    bool empty() const { return size_ == 0; }
    T &operator[](std::size_t i) { return data_[i]; }
    const T &operator[](std::size_t i) const { return data_[i]; }
    T &front() { return data_[0]; }
    const T &front() const { return data_[0]; }
    T &back() { return data_[size_ - 1]; }
    const T &back() const { return data_[size_ - 1]; }

    void reserve(std::size_t n) { if (n > cap_) grow(n); }
    void push_back(const T &v) {
        if (size_ == cap_) {
            const T copy = v;               // v may be one of ours
            grow(static_cast<std::size_t>(cap_) * 2);
            data_[size_++] = copy;
            return;
        }
        data_[size_++] = v;
    }
    void pop_back() { size_--; }
    void clear() { size_ = 0; }
    void resize(std::size_t n, const T &v = T()) {
        reserve(n);
        for (std::size_t i = size_; i < n; i++) data_[i] = v;
        size_ = static_cast<std::uint32_t>(n);
    }
    iterator erase(const_iterator at) { return erase(at, at + 1); }
    iterator erase(const_iterator from, const_iterator to) {
        T *f = data_ + (from - data_), *t = data_ + (to - data_);
        const std::size_t tail = static_cast<std::size_t>(end() - t);
        if (f != t && tail != 0) std::memmove(static_cast<void *>(f), t, tail * sizeof(T));
        size_ -= static_cast<std::uint32_t>(t - f);
        return f;
    }
    iterator insert(const_iterator at, const T &v) {
        const std::size_t k = static_cast<std::size_t>(at - data_);
        const T copy = v;
        if (size_ == cap_) grow(static_cast<std::size_t>(cap_) * 2);
        if (k < size_) std::memmove(static_cast<void *>(data_ + k + 1), data_ + k, (size_ - k) * sizeof(T));
        data_[k] = copy;
        size_++;
        return data_ + k;
    }
    void swap(SmallVec &o) {
        SmallVec t(static_cast<SmallVec &&>(o));
        o = static_cast<SmallVec &&>(*this);
        *this = static_cast<SmallVec &&>(t);
    }
    template <class It>
    void assign(It from, It to) {
        clear();
        for (; from != to; ++from) push_back(*from);
    }

    operator std::vector<T>() const { return std::vector<T>(begin(), end()); }
    bool operator==(const SmallVec &o) const {
        return size_ == o.size_ && (size_ == 0 || std::memcmp(data_, o.data_, size_ * sizeof(T)) == 0);
    }
    bool operator!=(const SmallVec &o) const { return !(*this == o); }

private:
    T *data_;
    std::uint32_t size_, cap_;
    alignas(T) unsigned char inline_[N * sizeof(T)];

    T *local() { return reinterpret_cast<T *>(inline_); }
    bool onHeap() const { return data_ != reinterpret_cast<const T *>(inline_); }
    void release() { if (onHeap()) std::free(data_); }
    void grow(std::size_t n) {
        if (n < 2 * static_cast<std::size_t>(N)) n = 2 * static_cast<std::size_t>(N);
        T *to = static_cast<T *>(std::malloc(n * sizeof(T)));
        if (to == nullptr) throw std::bad_alloc();
        if (size_ != 0) std::memcpy(static_cast<void *>(to), data_, size_ * sizeof(T));
        release();
        data_ = to;
        cap_ = static_cast<std::uint32_t>(n);
    }
    void take(SmallVec &o) {
        if (o.onHeap()) {
            data_ = o.data_;
            size_ = o.size_;
            cap_ = o.cap_;
            o.data_ = o.local();
            o.size_ = 0;
            o.cap_ = N;
        } else {
            assign(o.begin(), o.end());
            o.size_ = 0;
        }
    }
};

} // namespace ir

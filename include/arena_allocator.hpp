#pragma once

#include <memory>
#include <cstddef>
#include <new> // for bad_alloc

class arena_allocator {
    std::unique_ptr<std::byte[]> start;
    std::size_t offset;
    std::size_t capacity;  
    static std::size_t align_up (std::size_t n1, std::size_t n2); // aligns memory to the nearest multiple of alignment
public:
    arena_allocator (std::size_t n) : offset{0}, start{std::make_unique<std::byte[]>(n)}, capacity{n} {}
    void* allocate (std::size_t n, bool throw_on_fail = false, std::size_t alignment = alignof(std::max_align_t));
    void deallocate (void* ptr, std::size_t n);
    bool owns (void* ptr) const;
    void reset ();
};

void arena_allocator::reset () {
    offset = 0;
}

bool arena_allocator::owns (void* ptr) const{
    return ptr >= start.get() && ptr < start.get() + capacity;
}

std::size_t arena_allocator::align_up (std::size_t n1, std::size_t n2) {
    return (n1 + n2 - 1) & ~(n2 - 1);
}

void* arena_allocator::allocate (std::size_t n, bool throw_on_fail, std::size_t alignment) {
    std::size_t aligned = align_up(offset, alignment);

    if (aligned + n > capacity) {
        if (throw_on_fail) throw std::bad_alloc{};
        return nullptr;
    }  
    
    void* pos = start.get() + aligned;
    offset = aligned + n;
    return pos;
}

void arena_allocator::deallocate (void* ptr, std::size_t n) {}


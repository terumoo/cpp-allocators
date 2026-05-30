#pragma once

#include <cstddef>
#include <concepts>

template <typename T>
concept Allocator = requires(T a, std::size_t n, void*ptr) {
    { a.allocate(n) } -> std::same_as<void*>;
    { a.deallocate(ptr, n) };
    { a.owns(ptr) } -> std::same_as<bool>;
    { a.reset() };
};
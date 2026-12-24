#pragma once
#include <memory>
#include <cstddef>

template<typename T>
class Allocator {
public:
    using value_type = T;

    using size_type = std::size_t;
    using difference_type = std::ptrdiff_t;
    using propagate_on_container_move_assignment = std::true_type;

    using reference = T&;
    using pointer = T*;

    using const_reference = const T&;
    using const_pointer = const T*;


    Allocator() = default;

    template<typename U>
    Allocator(const Allocator<U>& other) {}

    pointer allocate(size_t size) {
        return static_cast<pointer>(std::malloc(sizeof(value_type) * size));
    }

    void deallocate(pointer ptr, size_t size) {
        free(ptr);
    }


    template<typename U, typename V>
    friend bool operator==(const Allocator<U>&, const Allocator<V>&) { 
        return true;
    }

    template<typename U, typename V>
    friend bool operator!=(const Allocator<U>& lhs, const Allocator<V>& rhs) {
        return !(lhs == rhs);
    }
};
#pragma once
#include <iterator>
#include <cstddef>
#include <iostream>


template<typename T>
class const_iterator;


template<typename T>
class iterator {
public:
    using iterator_category = std::random_access_iterator_tag;
    using difference_type = std::ptrdiff_t;
    using size_type = std::size_t;

    using value_type = T;

    using pointer = T*;
    using reference = T&;
    
    using const_pointer = const T*;
    using const_reference = const T&;

private:
    size_type offset_ = 0;
    pointer first_ = nullptr;
    size_type size_ = 0;
    pointer start_ = nullptr;
    pointer end_ = nullptr;

public:
    iterator() = default;
    
    explicit iterator(pointer ptr, pointer first, pointer start, pointer end)
    : first_(first), start_(start), end_(end) {
        
        if (ptr >= first) {
            offset_ = ptr - first;
        } else {
            offset_ = (end - first) + (ptr - start);
        }
    }

    explicit iterator(size_t position, pointer first, pointer start, size_t capacity) 
    : offset_(position), first_(first), start_(start), end_(start + capacity) {}

    
    reference operator*() {
        if (offset_ < end_ - first_) { 
            return *(first_ + offset_);
        } else {
            return *(start_ + (offset_ - (end_ - first_)));
        }
    }
    
    pointer operator->() { 
        return &**this;
    }

    reference operator*() const {
        if (offset_ < end_ - first_) { 
            return *(first_ + offset_);
        } else {
            return *(start_ + (offset_ - (end_ - first_)));
        }
    }

    pointer operator->() const { 
        return &**this;
    }

    iterator& operator++() {
        ++offset_;
        return *this;
    }

    iterator& operator--() {
        --offset_;
        return *this;
    }

    iterator operator++(int) {
        iterator temp = *this;
        ++(*this);
        return temp;
    }

    iterator operator--(int) {
        iterator temp = *this;
        --(*this);
        return temp;
    }

    iterator& operator+=(difference_type n) {
        if (n < 0) {
            offset_ -= static_cast<size_type>(-n);
        } else {
            offset_ += static_cast<size_type>(n);
        }
        return *this;
    }

    iterator& operator-=(difference_type n) {
        return (*this += -n);
    }

    iterator operator+(difference_type n) const {
        iterator temp = *this;
        return temp += n;
    }

    friend iterator operator+(difference_type n, const iterator& it) {
        iterator temp = it;
        return temp += n;
    }


    iterator operator-(difference_type n) const {
        iterator temp = *this;
        return temp -= n;
    }

    difference_type operator-(const iterator& other) const {
        if (offset_ >= other.offset_) {
            return static_cast<difference_type>(offset_ - other.offset_);
        } else {
            return -static_cast<difference_type>(other.offset_ - offset_);
        }
    }
    

    reference operator[](difference_type position) {
        return *(*this + position);
    }

    const_reference operator[](difference_type position) const {
        return *(*this + position);
    }

    bool operator==(const iterator& other) const {
        return offset_ == other.offset_ && &**this == &*other;
    }

    bool operator!=(const iterator& other) const {
        return !(*this == other);
    }

    bool operator<(const iterator& other) const {
        return (offset_ < other.offset_);
    }

    bool operator>(const iterator& other) const {
        return !(*this < other || *this == other);
    }

    bool operator<=(const iterator& other) const {
        return !(*this > other);
    }

    bool operator>=(const iterator& other) const {
        return !(*this < other);
    }

    friend class const_iterator<value_type>;
};


template<typename T>
class const_iterator {
public:
    using iterator_category = std::random_access_iterator_tag;
    using difference_type = std::ptrdiff_t;
    using size_type = std::size_t;

    using value_type = T;

    using pointer = const T*;
    using reference = const T&;

private:
    size_type offset_ = 0;
    pointer first_ = nullptr;
    size_type size_ = 0;
    pointer start_ = nullptr;
    pointer end_ = nullptr;

public:
    const_iterator() = default;
    
    explicit const_iterator(pointer ptr, pointer first, pointer start, pointer end)
    : first_(first), start_(start), end_(end) {
        
        if (ptr >= first) {
            offset_ = ptr - first;
        } else {
            offset_ = (end - first) + (ptr - start);
        }
    }

    explicit const_iterator(size_t position, pointer first, pointer start, size_t capacity) 
    : offset_(position), first_(first), start_(start), end_(start + capacity) {}

    const_iterator(const iterator<value_type>& iter) 
    : offset_(iter.offset_), first_(iter.first_), size_(iter.size_), start_(iter.start_), end_(iter.end_) {}


    reference operator*() const {
        if (offset_ < end_ - first_) { 
            return *(first_ + offset_);
        } else {
            return *(start_ + (offset_ - (end_ - first_)));
        }
    }

    pointer operator->() const { 
        return &**this;
    }

    const_iterator& operator++() {
        ++offset_;
        return *this;
    }

    const_iterator& operator--() {
        --offset_;
        return *this;
    }

    const_iterator operator++(int) {
        const_iterator temp = *this;
        ++(*this);
        return temp;
    }

    const_iterator operator--(int) {
        const_iterator temp = *this;
        --(*this);
        return temp;
    }

    const_iterator& operator+=(difference_type n) {
        if (n < 0) {
            offset_ -= static_cast<size_type>(-n);
        } else {
            offset_ += static_cast<size_type>(n);
        }
        return *this;
    }

    const_iterator& operator-=(difference_type n) {
        return (*this += -n);
    }

    const_iterator operator+(difference_type n) const {
        const_iterator temp = *this;
        return temp += n;
    }

    friend const_iterator operator+(difference_type n, const const_iterator& it) {
        const_iterator temp = it;
        return temp += n;
    }


    const_iterator operator-(difference_type n) const {
        const_iterator temp = *this;
        return temp -= n;
    }

    difference_type operator-(const const_iterator& other) const {
        if (offset_ >= other.offset_) {
            return static_cast<difference_type>(offset_ - other.offset_);
        } else {
            return -static_cast<difference_type>(other.offset_ - offset_);
        }
    }
    

    reference operator[](difference_type position) const {
        return *(*this + position);
    }

    bool operator==(const const_iterator& other) const {
        return offset_ == other.offset_ && &**this == &*other;
    }

    bool operator!=(const const_iterator& other) const {
        return !(*this == other);
    }

    bool operator<(const const_iterator& other) const {
        return (offset_ < other.offset_);
    }

    bool operator>(const const_iterator& other) const {
        return !(*this < other || *this == other);
    }

    bool operator<=(const const_iterator& other) const {
        return !(*this > other);
    }

    bool operator>=(const const_iterator& other) const {
        return !(*this < other);
    }
    
    friend bool operator==(const iterator<value_type>& lhs, const const_iterator& rhs) {
        return lhs.offset_ == rhs.offset_;
    }
    friend bool operator==(const const_iterator& lhs, const iterator<value_type>& rhs) {
        return lhs.offset_ == rhs.offset_;
    }
    friend bool operator!=(const iterator<value_type>& lhs, const const_iterator& rhs) {
        return lhs.offset_ != rhs.offset_;
    }
    friend bool operator!=(const const_iterator& lhs, const iterator<value_type>& rhs) {
        return lhs.offset_ != rhs.offset_;
    }
};



template<typename Iter>
class const_reverse_iterator;

template<typename Iter>
class reverse_iterator {
public:
    using iterator_category = typename Iter::iterator_category;
    using difference_type = typename Iter::difference_type;
    using size_type = typename Iter::size_type;

    using value_type = typename Iter::value_type;
    using pointer = typename Iter::pointer;
    using reference = typename Iter::reference;

    using const_pointer = const value_type*;
    using const_reference = const value_type&;

private:
    Iter base_;

public:
    explicit reverse_iterator(Iter base) : base_(base) {}

    Iter base() const { 
        return base_;
    }
    
    reference operator*() {
        Iter temp = base_;
        --temp;
        return *temp;
    }

    pointer operator->() { 
        return &**this;
    }
    

    reference operator*() const {
        Iter temp = base_;
        --temp;
        return *temp;
    }

    pointer operator->() const { 
        return &**this;
    }
    
    reverse_iterator& operator++() {
        --base_;
        return *this;
    }

    reverse_iterator& operator--() {
        ++base_;
        return *this;
    }

    reverse_iterator operator++(int) {
        reverse_iterator temp = *this;
        ++(*this);
        return temp;
    }

    reverse_iterator operator--(int) {
        reverse_iterator temp = *this;
        --(*this);
        return temp;
    }

    reverse_iterator& operator+=(difference_type n) {
        base_ -= n;
        return *this;
    }

    reverse_iterator& operator-=(difference_type n) {
        return (*this += -n);
    }

    reverse_iterator operator+(difference_type n) const {
        reverse_iterator temp = *this;
        temp += n;
        return temp;
    }

    friend reverse_iterator operator+(difference_type n, const reverse_iterator& iter) {
        return iter + n;
    }

    reverse_iterator operator-(difference_type n) const {
        reverse_iterator temp = *this;
        temp -= n;
        return temp;
    }

    friend reverse_iterator operator-(difference_type n, const reverse_iterator& iter) {
        return iter - n;
    }

    difference_type operator-(const reverse_iterator& other) const {
        return other.base_ - base_;
    }

    reference operator[](difference_type position) {
        return *(*this + position);
    }

    reference operator[](difference_type position) const {
        return *(*this + position);
    }

    bool operator==(const reverse_iterator& other) const {
        return base_ == other.base_;
    }

    bool operator!=(const reverse_iterator& other) const {
        return !(*this == other);
    }

    bool operator<(const reverse_iterator& other) const {
        return (base_ > other.base_);
    }

    bool operator>(const reverse_iterator& other) const {
        return !(*this < other || *this == other) ;
    }

    bool operator<=(const reverse_iterator& other) const {
        return !(*this > other);
    }

    bool operator>=(const reverse_iterator& other) const {
        return !(*this < other);
    }

    
    friend class const_reverse_iterator<const_iterator<value_type>>;
};



template<typename ConstIter>
class const_reverse_iterator {
public:
    using iterator_category = typename ConstIter::iterator_category;
    using difference_type = typename ConstIter::difference_type;
    using size_type = typename ConstIter::size_type;

    using value_type = typename ConstIter::value_type;
    using pointer = const typename ConstIter::value_type*;
    using reference = const typename ConstIter::value_type&;

private:
    ConstIter base_;

public:

    const_reverse_iterator(const ConstIter& const_iterator) 
    : base_(const_iterator) {}

    ConstIter base() const { 
        return base_;
    }

    reference operator*() const {
        ConstIter temp = base_;
        --temp;
        return *temp;
    }
    
    pointer operator->() const { 
        return &**this;
    }
    
    const_reverse_iterator& operator++() {
        --base_;
        return *this;
    }

    const_reverse_iterator& operator--() {
        ++base_;
        return *this;
    }

    const_reverse_iterator operator++(int) {
        const_reverse_iterator temp = *this;
        ++(*this);
        return temp;
    }

    const_reverse_iterator operator--(int) {
        const_reverse_iterator temp = *this;
        --(*this);
        return temp;
    }

    const_reverse_iterator& operator+=(difference_type n) {
        base_ -= n;
        return *this;
    }

    const_reverse_iterator& operator-=(difference_type n) {
        base_ += n;
        return *this;
    }

    const_reverse_iterator operator+(difference_type n) const {
        const_reverse_iterator temp = *this;
        return temp += n;
    }

    const_reverse_iterator operator-(difference_type n) const {
        const_reverse_iterator temp = *this;
        return temp -= n;
    }

    friend const_reverse_iterator operator+(difference_type n, const const_reverse_iterator& iter) {
        const_reverse_iterator temp = iter;
        return temp += n;
    }

    difference_type operator-(const const_reverse_iterator& other) const {
        return other.base_ - base_;
    }

    reference operator[](difference_type position) const {
        return *(*this + position);
    }

    bool operator==(const const_reverse_iterator& other) const {
        return base_ == other.base_;
    }

    bool operator!=(const const_reverse_iterator& other) const {
        return !(*this == other);
    }

    bool operator<(const const_reverse_iterator& other) const {
        return (base_ > other.base_);
    }

    bool operator>(const const_reverse_iterator& other) const {
        return !(*this < other || *this == other);
    }

    bool operator<=(const const_reverse_iterator& other) const {
        return !(*this > other);
    }

    bool operator>=(const const_reverse_iterator& other) const {
        return !(*this < other);
    }

    friend bool operator==(const const_reverse_iterator& lhs, const reverse_iterator<iterator<value_type>>& rhs) {
        return lhs.base_ == rhs.base_;
    }
    friend bool operator==(const reverse_iterator<iterator<value_type>>& lhs, const const_reverse_iterator& rhs) {
        return lhs.base_ == rhs.base_;
    }

    friend bool operator!=(const const_reverse_iterator& lhs, const reverse_iterator<iterator<value_type>>& rhs) {
        return lhs.base_ != rhs.base_;
    }
    friend bool operator!=(const reverse_iterator<iterator<value_type>>& lhs, const const_reverse_iterator& rhs) {
        return lhs.base_ != rhs.base_;
    }


    friend bool operator==(const const_reverse_iterator& lhs, const const_reverse_iterator& rhs) {
        return lhs.base_ == rhs.base_;
    }
    friend bool operator!=(const const_reverse_iterator& lhs, const const_reverse_iterator& rhs) {
        return !(lhs == rhs);
    }
};
#pragma once
#include <ranges.h>
#include <iostream>


template<typename PrevIterator, typename Cond>
class FilterIterator {
private:
    PrevIterator iter_;
    PrevIterator prev_end_;
    Cond condition_;

    void ValidateIterator(PrevIterator& iterator) {
        while (iterator != prev_end_ && !condition_(*iterator)) {
            ++iterator;
        }
    }


public: 
    using iterator_category = std::input_iterator_tag;
    using value_type = std::decay_t<decltype(*iter_)>;

    using reference = value_type&;
    using pointer = value_type*;

    using const_reference = const value_type&;
    using const_pointer = const value_type*;

    using difference_type = std::ptrdiff_t;
    using size_type = std::size_t;

public:

    FilterIterator(PrevIterator begin, PrevIterator end, Cond condition) 
    : iter_(begin), prev_end_(end), condition_(std::move(condition)) {
        ValidateIterator(iter_);
    }

    auto operator*() {
        return *iter_;
    }
    const_reference operator*() const {
        return *iter_;
    }

    const_pointer operator->() const {
        return &(**this);
    }
    pointer operator->() {
        return &(**this);
    }

    FilterIterator& operator++() {
        ++iter_;
        ValidateIterator(iter_);
        return *this;
    }

    bool operator==(const FilterIterator& other) const {
        return iter_ == other.iter_;
    }

    bool operator!=(const FilterIterator& other) const {
        return !(*this == other);
    }
};


template<typename Cond>
class Filter {
private:
    Cond condition_;
public:
    Filter(Cond condition) : condition_(std::move(condition)) {}

    template<typename LeftRange>
    auto ApplyToRange(LeftRange&& left_range) { 
        auto begin = FilterIterator(left_range.begin(), left_range.end(), condition_);
        auto end = FilterIterator(left_range.end(), left_range.end(), condition_);

        return Range(begin, end);
    }
};
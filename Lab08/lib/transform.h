#pragma once
#include <iterator>
#include "ranges.h"
#include <iostream>


template<typename PrevIterator, typename Func>
class TransformIterator {
private:
    PrevIterator iter_;
    Func func_;
public: 
    using iterator_category = std::input_iterator_tag;
    using value_type = std::decay_t<decltype(func_(*iter_))>;
    using difference_type = std::ptrdiff_t;

public:

    TransformIterator(const PrevIterator& begin, Func func) 
    : iter_(begin), func_(std::move(func)) {}

    auto operator*() {
        return func_(*iter_);
    }

    TransformIterator& operator++() {
        ++iter_;
        return *this;
    }

    bool operator==(const TransformIterator& other) const {
        return iter_ == other.iter_;
    }

    bool operator!=(const TransformIterator& other) const {
        return !(*this == other);
    }
};


template<typename Func>
class Transform {
private:
    Func func_;
public:
    Transform(Func func) : func_(std::move(func)) {}

    template<typename LeftRange>
    auto ApplyToRange(LeftRange&& left_range) { 
        auto begin = TransformIterator(std::forward<LeftRange>(left_range).begin(), func_);
        auto end = TransformIterator(std::forward<LeftRange>(left_range).end(), func_);

        return Range(begin, end);
    }
};
#pragma once
#include "ranges.h"
#include <queue>
#include <memory>


template<typename PrevIterator, typename Good, typename Unexpected>
struct ExceptionComponents {
    PrevIterator iter_;
    PrevIterator end_;
    std::queue<Good> good_flow_;
    std::queue<Unexpected> unexpected_flow_;

    ExceptionComponents(const PrevIterator& iter, const PrevIterator& end) 
    : iter_(iter), end_(end) {}

    void ExtractValue() {
        if (iter_ == end_) { return ; }
        
        auto value = *iter_;

        if (value.has_value()) {
            good_flow_.push(std::move(*value));
        } else {
            unexpected_flow_.push(std::move(value.error()));
        }
    
        ++iter_;
    }
};



template<typename PrevIterator, typename Good, typename Unexpected>
class GoodIterator {
private:
    using shared_type = ExceptionComponents<PrevIterator, Good, Unexpected>;
    std::shared_ptr<shared_type> components_;
public:
    using value_type = Good;
    using iterator_category = std::input_iterator_tag;

    using reference = value_type&;
    using const_reference = const value_type&;
    using difference_type = std::ptrdiff_t;


    GoodIterator(const std::shared_ptr<shared_type>& shared_iter) : components_(shared_iter) {
        while (components_->good_flow_.empty() && components_->iter_ != components_->end_) {
            components_->ExtractValue();
        }
    }

    GoodIterator& operator++() {
        if (!components_->good_flow_.empty()) {
            components_->good_flow_.pop();
        }
        while (components_->good_flow_.empty() && components_->iter_ != components_->end_) {
            components_->ExtractValue();
        }
        return *this;
    }

    reference operator*() {
        return components_->good_flow_.front();
    }
    const_reference operator*() const {
        return components_->good_flow_.front();
    }

    bool operator==(const GoodIterator& other) const {
        bool this_end = (components_->good_flow_.empty() && components_->iter_ == components_->end_);
        bool other_end = (other.components_->good_flow_.empty() && other.components_->iter_ == other.components_->end_);

        if (this_end && other_end) {
            return true;
        }
        if (this_end != other_end) {
            return false;
        }
        return (components_ == other.components_) && (components_->iter_ == other.components_->iter_);
    }

    bool operator!=(const GoodIterator& other) const {
        return !(*this == other);
    }
};



template<typename PrevIterator, typename Good, typename Unexpected>
class BadIterator {
private:
    using shared_type = ExceptionComponents<PrevIterator, Good, Unexpected>;
    std::shared_ptr<shared_type> components_;

public:
    using value_type = Unexpected;
    using iterator_category = std::input_iterator_tag;

    using reference = value_type&;
    using const_reference = const value_type&;
    using difference_type = std::ptrdiff_t;


    BadIterator(const std::shared_ptr<shared_type>& shared_iter) : components_(shared_iter) {
        while (components_->unexpected_flow_.empty() && components_->iter_ != components_->end_) {
            components_->ExtractValue();
        }
    }

    BadIterator& operator++() {
        if (!components_->unexpected_flow_.empty()) {
            components_->unexpected_flow_.pop();
        }
        while (components_->unexpected_flow_.empty() && components_->iter_ != components_->end_) {
            components_->ExtractValue();
        }
        return *this;
    }

    reference operator*() {
        return components_->unexpected_flow_.front();
    }
    const_reference operator*() const {
        return components_->unexpected_flow_.front();
    }

    bool operator==(const BadIterator& other) const {
        bool this_end = (components_->unexpected_flow_.empty() && components_->iter_ == components_->end_);
        bool other_end = (other.components_->unexpected_flow_.empty() && other.components_->iter_ == other.components_->end_);

        if (this_end && other_end) {
            return true;
        }
        if (this_end != other_end) {
            return false;
        }
        return (components_ == other.components_) && (components_->iter_ == other.components_->iter_);

    }

    bool operator!=(const BadIterator& other) const {
        return !(*this == other);
    }
};



class SplitExpected {
public:
    SplitExpected() {}

    template<typename LeftRange>
    auto ApplyToRange(LeftRange&& left_range) {
        using PrevIter = decltype(std::begin(left_range));
        
        using ExpType = std::decay_t<decltype(*left_range.begin())>;
        
        using Good = typename ExpType::value_type;
        using Unexpected = typename ExpType::error_type;

        using SharedState = ExceptionComponents<PrevIter, Good, Unexpected>;

        auto begin_state = std::make_shared<SharedState>(left_range.begin(), left_range.end());
        auto end_state   = std::make_shared<SharedState>(left_range.end(), left_range.end());

        return std::pair(
            Range(BadIterator(begin_state), BadIterator(end_state)),
            Range(GoodIterator(begin_state), GoodIterator(end_state))
        );
    }
};
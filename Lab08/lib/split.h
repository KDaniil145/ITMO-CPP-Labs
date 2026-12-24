#pragma once
#include <iterator>
#include <string>
#include <sstream>
#include <iostream>


template<typename PrevIterator>
class SplitIterator {
private:
    PrevIterator iter_;
    PrevIterator end_;
    std::string delimiters_;
    std::string token_ = "";

void SetToken() {
    token_ = "";
    if (iter_ == end_) {
        return ;
    }

    char sym;
    while ((*iter_).get(sym)) {
        if (delimiters_.find(sym) != std::string::npos) {
            return ;
        }
        token_ += sym;
    }

    ++iter_;
}

public:
    using iterator_category = std::input_iterator_tag;
    using value_type = std::string;
    using reference = value_type&;
    using difference_type = std::ptrdiff_t;


    SplitIterator(const PrevIterator& iter, const PrevIterator& end, const std::string& delimiters) 
    : iter_(iter), end_(end), delimiters_(delimiters) {
        if (iter != end) {
            SetToken();
        }
    }

    reference operator*() {
        return token_;
    }

    SplitIterator& operator++() {
        SetToken();
        return *this;
    }

    bool operator==(const SplitIterator& other) const {
        return iter_ == other.iter_ && token_ == other.token_;
    }
    bool operator!=(const SplitIterator& other) const {
        return !(*this == other);
    }
};



class Split {
private:
    std::string delimiters_;
public:
    Split(const std::string& delimiters) : delimiters_(delimiters) {}

    template<typename LeftRange>
    auto ApplyToRange(LeftRange&& left_range) {
        auto begin = SplitIterator(left_range.begin(), left_range.end(), delimiters_);
        auto end = SplitIterator(left_range.end(), left_range.end(), delimiters_);
        
        return Range(begin, end);
    }
};
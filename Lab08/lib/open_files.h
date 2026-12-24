#pragma once
#include <fstream>
#include <memory>


template<typename PrevIterator>
class OpenFilesIterator {
private:
    PrevIterator iter_;
    PrevIterator end_;
    std::shared_ptr<std::ifstream> cur_stream_;

public:
    using iterator_category = std::input_iterator_tag;
    using value_type = std::ifstream;

    using reference = value_type&;
    using pointer = value_type*;

    using const_reference = const value_type&;
    using const_pointer = const value_type*;

    using difference_type = std::ptrdiff_t;
    using size_type = std::size_t;


    OpenFilesIterator(const PrevIterator& iter, const PrevIterator& end) 
    : iter_(iter), end_(end), cur_stream_(std::make_shared<std::ifstream>()) {
        if (iter_ != end_) {
            cur_stream_->open(*iter_);
        }
    }

    value_type& operator*() {
        return (*cur_stream_);
    }

    OpenFilesIterator& operator++() {
        if (cur_stream_->is_open()) {
            cur_stream_->close();
        }

        ++iter_;

        if (iter_ != end_) {
            cur_stream_->open(*iter_);
        }

        return *this;
    }

    bool operator==(const OpenFilesIterator& other) const {
        return iter_ == other.iter_;
    }

    bool operator!=(const OpenFilesIterator& other) const {
        return !(*this == other);
    }
};


class OpenFiles {
private:
public:

    template<typename LeftRange>
    auto ApplyToRange(LeftRange&& left_range) {
        auto begin = OpenFilesIterator(left_range.begin(), left_range.end());
        auto end = OpenFilesIterator(left_range.end(), left_range.end());

        return Range(begin, end);
    }
};
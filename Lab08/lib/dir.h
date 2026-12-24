#pragma once
#include <filesystem>
#include <iterator>


class DirIterator {
private:
    using Iterator = std::filesystem::recursive_directory_iterator;
    Iterator iter_;
    bool recursive_;

public:
    using iterator_category = std::input_iterator_tag;
    using value_type = std::filesystem::path;

    using reference = value_type&;
    using pointer = value_type*;

    using difference_type = std::ptrdiff_t;
    using size_type = std::size_t;


    DirIterator(const Iterator& iter, bool recursive = true) 
        : iter_(iter), recursive_(recursive) {
        if (!recursive_ && iter_ != Iterator()) {
            iter_.disable_recursion_pending();
        }
    }

    const value_type& operator*() const {
        return iter_->path();
    }
    
    value_type& operator*() {
        return const_cast<value_type&>(iter_->path());
    }

    DirIterator& operator++() {
        ++iter_;
        if (!recursive_ && iter_ != Iterator()) {
            iter_.disable_recursion_pending();
        }
        return *this;
    }

    bool operator==(const DirIterator& other) const {
        return iter_ == other.iter_;
    }

    bool operator!=(const DirIterator& other) const {
        return !(*this == other);
    }
};


class Dir {
    std::filesystem::path path_;
    bool recursive_;
public:
    Dir(const std::filesystem::path& path, bool recursive = true) 
        : path_(path), recursive_(recursive) {}

    auto begin() {
        return DirIterator(std::filesystem::recursive_directory_iterator(path_), recursive_);
    }
    
    auto end() {
        return DirIterator(std::filesystem::recursive_directory_iterator(), recursive_);
    }
};
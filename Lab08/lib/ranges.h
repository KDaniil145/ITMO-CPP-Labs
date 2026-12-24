#pragma once


template<typename Iterator>
class Range {
private:
    Iterator begin_;
    Iterator end_;
public:
    using iterator = Iterator;
    using const_iterator = Iterator;

    Range(Iterator begin, Iterator end) 
    : begin_(begin), end_(end) {}

    Iterator begin() const {
        return begin_;
    }
    Iterator end() const {
        return end_;
    }
};  


template<typename LeftRange, typename RightAdapter>
auto operator|(LeftRange&& left_range, RightAdapter&& right_adapter)
-> decltype(std::forward<RightAdapter>(right_adapter).ApplyToRange(std::forward<LeftRange>(left_range))) {
    return std::forward<RightAdapter>(right_adapter).ApplyToRange(std::forward<LeftRange>(left_range));
}


template <typename Key, typename Value>
struct KV {
	Key key;
	Value value;
};

template <typename Base, typename Joined>
struct JoinResult {
	Base base;
	std::optional<Joined> joined;

    bool operator==(const JoinResult& other) const {
        return base == other.base && joined == other.joined;
    }
};


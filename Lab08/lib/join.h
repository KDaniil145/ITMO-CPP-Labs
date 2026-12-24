#pragma once
#include "ranges.h"
#include <unordered_map>
#include <optional>
#include <utility>
#include <memory>
#include <type_traits>


template<typename Iterator, typename Map, typename Selector1, typename Selector2>
class JoinIterator {
private:
    Iterator iter_;
    Iterator end_;

    std::shared_ptr<Map> shared_kv_map_;
    Selector1 left_selector_;
    Selector2 right_selector_;

    using Key = typename Map::key_type;
    using Value = typename Map::mapped_type;
    using MapIterator = std::decay_t<decltype(shared_kv_map_->begin())>;

    MapIterator cur_right_;
    MapIterator end_right_; 
    std::optional<Value> cur_optional_;


    void ValidateIterator() {
        if (iter_ != end_) {
            auto left_key = left_selector_(*iter_);
            auto values = shared_kv_map_->equal_range(left_key);

            cur_right_ = values.first;
            end_right_ = values.second;

            if (cur_right_ != end_right_) {
                cur_optional_ = cur_right_->second;
                return ;
            } else {
                cur_optional_ = std::nullopt;
                return ;
            }
        }

        cur_optional_ = std::nullopt;
        cur_right_ = shared_kv_map_->end();
        end_right_ = shared_kv_map_->end();
    }


public:
    using iterator_category = std::input_iterator_tag;
    using value_type = JoinResult<typename std::iterator_traits<Iterator>::value_type, Value>;


    JoinIterator(Iterator begin, Iterator end, std::shared_ptr<Map> map, Selector1 selector1, Selector2 selector2)
    : iter_(begin), end_(end), shared_kv_map_(map), left_selector_(std::move(selector1)), right_selector_(std::move(selector2)) {
        if (iter_ != end_) {
            ValidateIterator();
        } else {
            cur_optional_ = std::nullopt;
            cur_right_ = shared_kv_map_->end();
            end_right_ = shared_kv_map_->end();
        }
    }


    auto operator*() {
        return JoinResult{*iter_, cur_optional_};
    }

    JoinIterator& operator++() {
        if (iter_ == end_) { 
            return *this;
        }

        if (cur_right_ != end_right_) {
            ++cur_right_;
            if (cur_right_ != end_right_) {
                cur_optional_ = cur_right_->second;
                return *this;
            }
        }

        ++iter_;

        if (iter_ != end_) {
            ValidateIterator();
        } else {
            cur_optional_ = std::nullopt;
            cur_right_ = shared_kv_map_->end();
            end_right_ = shared_kv_map_->end();
        }

        return *this;
    }

    bool operator==(const JoinIterator& other) const {
        return (iter_ == other.iter_ && cur_right_ == other.cur_right_);
    }
    bool operator!=(const JoinIterator& other) const {
        return !(*this == other);
    }
};  



template<typename Iterator, typename Map>
class JoinIterator<Iterator, Map, void, void> {
private:
    Iterator iter_;
    Iterator end_;

    std::shared_ptr<Map> shared_kv_map_;

    using Key = typename Map::key_type;
    using Value = typename Map::mapped_type;
    using MapIterator = std::decay_t<decltype(shared_kv_map_->begin())>;

    MapIterator cur_right_;
    MapIterator end_right_; 
    std::optional<Value> cur_optional_;


    void ValidateIterator() {
        if (iter_ != end_) {
            auto left_key = (*iter_).key;
            auto values = shared_kv_map_->equal_range(left_key);

            cur_right_ = values.first;
            end_right_ = values.second;

            if (cur_right_ != end_right_) {
                cur_optional_ = cur_right_->second;
                return ;
            } else {
                cur_optional_ = std::nullopt;
                return ;
            }
        }

        cur_optional_ = std::nullopt;
        cur_right_ = shared_kv_map_->end();
        end_right_ = shared_kv_map_->end();
    }


public:
    using iterator_category = std::input_iterator_tag;
    using value_type = JoinResult<std::decay_t<decltype((*iter_).value)>, Value>;


    JoinIterator(Iterator begin, Iterator end, std::shared_ptr<Map> map)
    : iter_(begin), end_(end), shared_kv_map_(map) {
        if (iter_ != end_) {
            ValidateIterator();
        } else {
            cur_optional_ = std::nullopt;
            cur_right_ = shared_kv_map_->end();
            end_right_ = shared_kv_map_->end();
        }
    }


    auto operator*() {
        return JoinResult{(*iter_).value, cur_optional_};
    }

    JoinIterator& operator++() {
        if (iter_ == end_) { 
            return *this;
        }

        if (cur_right_ != end_right_) {
            ++cur_right_;
            if (cur_right_ != end_right_) {
                cur_optional_ = cur_right_->second;
                return *this;
            }
        }

        ++iter_;

        if (iter_ != end_) {
            ValidateIterator();
        } else {
            cur_optional_ = std::nullopt;
            cur_right_ = shared_kv_map_->end();
            end_right_ = shared_kv_map_->end();
        }

        return *this;
    }

    bool operator==(const JoinIterator& other) const {
        return (iter_ == other.iter_ && cur_right_ == other.cur_right_);
    }
    bool operator!=(const JoinIterator& other) const {
        return !(*this == other);
    }
};  


template<typename RightRange, typename Selector1, typename Selector2>
class JoinAdapter {
private:
    RightRange cur_range_;
    Selector1 left_selector_;
    Selector2 right_selector_;

public:
    JoinAdapter(RightRange cur, Selector1 selector1, Selector2 selector2)
    : cur_range_(cur), left_selector_(std::move(selector1)), right_selector_(std::move(selector2)) {}
    

    template<typename LeftRange>
    auto ApplyToRange(LeftRange&& left_range) {
        using Value = std::decay_t<decltype(*cur_range_.begin())>;
        using Key = std::decay_t<decltype(right_selector_(*cur_range_.begin()))>;

        auto shared_kv_map_ = std::make_shared<std::unordered_multimap<Key, Value>>();
        for (auto&& elem : cur_range_) {
            shared_kv_map_->emplace(right_selector_(elem), elem); // ну вот тут про std::forward подумать еще 
        }

        return Range(JoinIterator(left_range.begin(), left_range.end(),
                                  shared_kv_map_, left_selector_, right_selector_),
                     JoinIterator(left_range.end(), left_range.end(),
                                  shared_kv_map_, left_selector_, right_selector_));
    }
};



template<typename RightRange>
class JoinAdapter<RightRange, void, void> {
private:
    RightRange cur_range_;

public:
    JoinAdapter(RightRange cur)
    : cur_range_(cur) {}
    

    template<typename LeftRange>
    auto ApplyToRange(LeftRange&& left_range) {
        using Value = std::decay_t<decltype((*cur_range_.begin()).value)>;
        using Key = std::decay_t<decltype((*cur_range_.begin()).key)>;

        auto shared_kv_map_ = std::make_shared<std::unordered_multimap<Key, Value>>();
        for (auto&& elem : cur_range_) {
            shared_kv_map_->emplace(elem.key, elem.value); // ну вот тут про std::forward подумать еще 
        }

        using LeftIter = decltype(std::forward<LeftRange>(left_range).begin());
        using MapType = std::decay_t<decltype(*shared_kv_map_)>;
        using IteratorType = JoinIterator<LeftIter, MapType, void, void>;

        auto begin = IteratorType(std::forward<LeftRange>(left_range).begin(), std::forward<LeftRange>(left_range).end(),
                                  shared_kv_map_);

        auto end = IteratorType(std::forward<LeftRange>(left_range).end(), std::forward<LeftRange>(left_range).end(),
                                shared_kv_map_);

        return Range(begin, end);
    }
};



template<typename RightRange, typename Selector1, typename Selector2>
auto Join(RightRange&& right, Selector1 sel1, Selector2 sel2) {
    return JoinAdapter<std::decay_t<RightRange>, Selector1, Selector2>{std::forward<RightRange>(right), sel1, sel2};
}

template<typename RightRange>
auto Join(RightRange&& right) {
    return JoinAdapter<std::decay_t<RightRange>, void, void>{std::forward<RightRange>(right)};
}


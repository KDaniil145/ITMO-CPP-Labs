#pragma once
#include "ranges.h"
#include <vector>
#include <utility>
#include <map>

template<typename DefaultValue, typename Aggregator, typename KeyGetter>
class AggregateByKey {
private:
    DefaultValue default_value_;
    Aggregator aggregator_;
    KeyGetter key_getter_;

public:
    AggregateByKey(const DefaultValue& value, Aggregator aggregator, KeyGetter getter) 
    : default_value_(value), aggregator_(aggregator), key_getter_(getter) {}

    template<typename LeftRange>
    auto ApplyToRange(LeftRange&& left_range) {
        using Key = decltype(key_getter_(*left_range.begin()));

        std::map<Key, size_t> elements_indexes;
        std::vector<std::pair<Key, DefaultValue>> elements;

        for (const auto& value : left_range) {
            auto key = key_getter_(value);
            auto it = elements_indexes.find(key);

            if (it == elements_indexes.end()) {
                elements_indexes[key] = elements.size();
                elements.emplace_back(key, default_value_);
                it = elements_indexes.find(key);
            }

            aggregator_(value, elements[it->second].second);
        }

        return elements;
    }
};
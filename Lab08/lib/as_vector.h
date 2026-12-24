#pragma once
#include <vector>
#include <iostream>


class AsVector {
public:

    template<typename LeftRange>
    auto ApplyToRange(LeftRange&& left_range) {
        using T = std::decay_t<decltype(*left_range.begin())>;
        std::vector<T> res;

        for (auto&& value : std::forward<LeftRange>(left_range)) {
            res.push_back(std::forward<decltype(value)>(value));
        }

        return res;
    }
};
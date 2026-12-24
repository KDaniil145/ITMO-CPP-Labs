#pragma once
#include "filter.h"
#include "transform.h"
#include <optional>

class DropNullopt {
private:
public:
    DropNullopt() = default;

    template<typename LeftRange>
    auto ApplyToRange(LeftRange left_range) {

        return left_range | Filter([](auto opt) { return opt.has_value(); }) 
                          | Transform([](auto opt) { return *opt; });
    }
};
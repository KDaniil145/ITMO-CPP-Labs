#pragma once
#include "ranges.h"
#include <string>
#include <iostream>

template<typename Container>
class AsDataFlow {
private:
    Container& container_;

public: 
    using value_type = typename Container::value_type;

    using reference = typename Container::reference;
    using const_reference = typename Container::const_reference;

    using iterator = typename Container::iterator;
    using const_iterator = typename Container::const_iterator;

    using size_type = typename Container::size_type;
    using difference_type = typename Container::difference_type;
    

    AsDataFlow(Container& container) 
    : container_(container) {}
    
    auto begin() {
        return container_.begin();
    }
    auto end() {
        return container_.end();
    }
    auto begin() const {
        return container_.begin();
    }
    auto end() const {
        return container_.end();
    }
};



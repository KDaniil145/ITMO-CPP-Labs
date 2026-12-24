#pragma once
#include <utility>
#include <stdexcept>

template<typename... Args>
class Tuple;

template<>
class Tuple<> {
public:
    Tuple() = default;

    template<size_t I>
    decltype(auto) get() {
        throw std::out_of_range("Индекс Tuple вне диапазона");
    }

    template<size_t I>
    decltype(auto) get() const {
        throw std::out_of_range("Индекс Tuple вне диапазона");
    }
};

template<typename Arg, typename... Other>
class Tuple<Arg, Other...> {
private:
    Arg head_;
    Tuple<Other...> tuple_;

public:
    Tuple(Arg arg, Other... tuple) 
    : head_(std::move(arg)), tuple_(std::move(tuple)...) {}


    template<size_t I>
    decltype(auto) get() {
        if constexpr (I == 0) {
            return (head_);
        } else {
            return tuple_.template get<I - 1>();
        }
    }

    template<size_t I>
    decltype(auto) get() const {
        if constexpr (I == 0) {
            return (head_);
        } else {
            return tuple_.template get<I - 1>();
        }
    }
};


template<typename Arg>
class Tuple<Arg> {
    Arg head_;
public:
    Tuple(Arg arg) : head_(std::move(arg)) {}

    template<size_t I>
    Arg& get() {
        if constexpr (I == 0) {
            return (head_);
        } else {
            throw std::out_of_range("Индекс Tuple вне диапазона");
        }
    }

    template<size_t I>
    const Arg& get() const {
        if constexpr (I == 0) {
            return (head_);
        } else {
            throw std::out_of_range("Индекс Tuple вне диапазона");
        }
    }
};

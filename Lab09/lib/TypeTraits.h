#pragma once

namespace my_std {

template<typename T>
struct remove_cv { 
    using type = T;
};

template<typename T>
struct remove_cv<const T> {
    using type = T;
};

template<typename T>
struct remove_cv<volatile T> {
    using type = T;
};

template<typename T>
struct remove_cv<const volatile T> {
    using type = T;
};

template<typename T>
using remove_cv_t = typename remove_cv<T>::type;



template<typename T>
struct remove_const {
    using type = T;
};

template<typename T>
struct remove_const<const T> {
    using type = T;
};

template<typename T>
using remove_const_t = typename remove_const<T>::type;



template<typename T>
struct remove_volatile {
    using type = T;
};

template<typename T>
struct remove_volatile<volatile T> {
    using type = T;
};

template<typename T>
using remove_volatile_t = typename remove_volatile<T>::type;



template<typename T>
struct remove_reference {
    using type = T;
};

template<typename T>
struct remove_reference<T&> {
    using type = T;
};

template<typename T>
struct remove_reference<T&&> {
    using type = T;
};


template<typename T>
using remove_reference_t = typename remove_reference<T>::type;

template<typename T>
using remove_cvref_t = remove_cv_t<remove_reference_t<T>>;


template<typename T, T val>
struct integral_constant {
    static constexpr T value = val;
    using value_type = T;
    using type = integral_constant<T, value>;
    constexpr operator value_type() const {
        return value;
    }
};


template<bool Cond, typename T = void>
struct enable_if {};

template<typename T>
struct enable_if<true, T> {
    using type = T;
};

template<bool Cond, typename T>
using enable_if_t = enable_if<Cond, T>::type;


template<bool T>
using bool_constaint = integral_constant<bool, T>;

using true_type = bool_constaint<true>;
using false_type = bool_constaint<false>;


template<typename T>
struct is_lvalue_reference : false_type {};

template<typename T>
struct is_lvalue_reference<T&> : true_type {};

template<typename T>
inline constexpr bool is_lvalue_reference_v = is_lvalue_reference<T>::value;


template<typename T>
struct is_pointer : false_type {};

template<typename T>
struct is_pointer<T*> : true_type {};

template<typename T>
inline constexpr bool is_pointer_v = is_pointer<T>::value;


template<typename T>
struct is_member_function_pointer : false_type {};

template<typename Res, typename Call, typename... Args>
struct is_member_function_pointer<Res (Call::*)(Args...)> : true_type {};

template<typename Res, typename Call, typename... Args>
struct is_member_function_pointer<Res (Call::*)(Args...) const> : true_type {};

template<typename T>
inline constexpr bool is_member_function_pointer_v = is_member_function_pointer<T>::value;


template<size_t... Indexes>
struct index_sequence {};

template<size_t N, size_t... Indexes>
struct make_index_sequence_impl {
    using type = typename make_index_sequence_impl<N - 1, N - 1, Indexes...>::type;
};

template<size_t... Indexes>
struct make_index_sequence_impl<0, Indexes...> {
    using type = index_sequence<Indexes...>;
};

template<size_t N>
using make_index_sequence = typename make_index_sequence_impl<N>::type;


template<typename T>
struct is_void : false_type {};

template<>
struct is_void<void> : true_type {};

template<typename T>
inline constexpr bool is_void_v = is_void<T>::value;


template<typename T>
T&& Declval() noexcept {}


template<bool Condition, typename TrueType, typename FalseType>
struct conditional {
    using type = TrueType;
};

template<typename TrueType, typename FalseType>
struct conditional<false, TrueType, FalseType> {
    using type = FalseType;
};

template<bool Condition, typename TrueType, typename FalseType>
using conditional_t = typename conditional<Condition, TrueType, FalseType>::type;


template<typename T>
struct is_array : false_type {};

template<typename T>
struct is_array<T[]> : true_type {};

template<typename T, size_t N>
struct is_array<T[N]> : true_type {};

template<typename T>
inline constexpr bool is_array_v = is_array<T>::value;


template<typename T>
struct remove_extent {
    using type = T;
};

template<typename T>
struct remove_extent<T[]> {
    using type = T;
};

template<typename T, size_t N>
struct remove_extent<T[N]> {
    using type = T;
};

template<typename T>
using remove_extent_t = typename remove_extent<T>::type;


template<typename T>
struct decay {
private:
    using no_ref = remove_reference_t<T>;

public:
    using type = conditional_t<
        is_array_v<no_ref>,
        remove_extent_t<no_ref>*,
        remove_cv_t<no_ref>
    >;
};

template<typename T>
using decay_t = typename decay<T>::type;
}


template<typename T>
T&& Declval() noexcept;
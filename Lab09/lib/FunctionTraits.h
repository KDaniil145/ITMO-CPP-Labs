#pragma once
#include "TypeTraits.h"

template<typename T>
struct function_traits;

template<typename Res, typename Arg>
struct function_traits<Res (Arg)> {
    using result_type = Res;
    using argument_type = Arg;
};

template<typename Res, typename Arg>
struct function_traits<Res (*)(Arg)> {
    using result_type = Res;
    using argument_type = Arg;
};

template<typename Res, typename Arg>
struct function_traits<Res (&)(Arg)> {
    using result_type = Res;
    using argument_type = Arg;
};

template<typename Res, typename Call, typename Arg>
struct function_traits<Res (Call::*)(Arg)> {
    using result_type = Res;
    using argument_type = Arg;
};

template<typename Res, typename Call, typename Arg>
struct function_traits<Res (Call::*)(Arg) const> {
    using result_type = Res;
    using argument_type = Arg;
};

template<typename Func>
struct function_traits : function_traits<decltype(&Func::operator())> {};
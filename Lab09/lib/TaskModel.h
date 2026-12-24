#pragma once
#include "TFuture.h"
#include "Tuple.h"
#include "TaskDetails.h"
#include "TypeTraits.h"
#include <utility>



template<typename T>
struct TaskResultT {
    using type = T;
};

template<typename T>
struct TaskResultT<TFuture<T>> {
    using type = T;
};

template<typename T>
using task_result_t = typename TaskResultT<my_std::remove_cvref_t<T>>::type;


template<
        typename Func,
        typename... Args,
        my_std::enable_if_t<!my_std::is_member_function_pointer_v<my_std::remove_cvref_t<Func>>, bool> = false
        >
decltype(auto) Invoke(Func&& func, Args&&... args) {
    return std::forward<Func>(func)(std::forward<Args>(args)...);
}

template<    
        typename Method,
        typename Obj,
        typename... Args,
        my_std::enable_if_t<my_std::is_member_function_pointer_v<my_std::remove_cvref_t<Method>>, bool> = false
        >
decltype(auto) Invoke(Method&& method, Obj&& obj, Args&&... args) {
    if constexpr (my_std::is_pointer_v<my_std::remove_cvref_t<Obj>>) {
        return (std::forward<Obj>(obj)->*method)(std::forward<Args>(args)...);
    } else {
        return (std::forward<Obj>(obj).*method)(std::forward<Args>(args)...);
    }
}


template<typename T>
decltype(auto) GetArgument(T&& arg) {
    return std::forward<T>(arg);
}

template<typename T>
decltype(auto) GetArgument(TFuture<T>& arg) {
    return arg.get();
}



template<typename Func, typename... Args>
class SomeTask : public TaskResultBase<my_std::remove_cvref_t<decltype(Invoke(Declval<Func>(), 
                                                                      Declval<task_result_t<Args>>()...))>> {
public:
    using result_type = my_std::remove_cvref_t<decltype(Invoke(Declval<Func>(), Declval<task_result_t<Args>>()...))>;

private:
    my_std::decay_t<Func> func_;
    Tuple<my_std::decay_t<Args>...> args_;

    template<std::size_t... I>
    result_type CalculateResult(my_std::index_sequence<I...>) {
        return Invoke(func_, GetArgument(args_.template get<I>())...);
    }

public:
    template<typename F, typename... As>
    SomeTask(F&& func, As&&... args)
    : func_(std::forward<F>(func)), args_(std::forward<As>(args)...) {}

    void CalculateSelf() override {
        if (this->IsCalculated()) {
            return;
        }
        if (this->IsCalculating()) {
            throw std::runtime_error("Обнаружен цикл зависимостей");
        }

        this->calculating_ = true;

        try {
            if constexpr (my_std::is_void_v<result_type>) {
                CalculateResult(my_std::make_index_sequence<sizeof...(Args)>{});
            } else {
                this->SaveResult(CalculateResult(my_std::make_index_sequence<sizeof...(Args)>{}));
            }

            this->calculated_ = true;
            this->calculating_ = false;

        } catch (...) {
            this->calculating_ = false;
            throw;
        }
    }
};
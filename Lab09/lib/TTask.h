#pragma once
#include "TFuture.h"
#include "FunctionTraits.h"
#include "TaskDetails.h"
#include "TypeTraits.h"
#include <stdexcept>



class TTask {
private:
    TaskBase* base_ptr_ = nullptr;
    TTaskScheduler* sheduler_ptr_ = nullptr;

public:
    TTask() = default;

    TTask(TaskBase* base_ptr, TTaskScheduler* sheduler_ptr)
    : base_ptr_(base_ptr), sheduler_ptr_(sheduler_ptr) {}

    
    template<typename Res>
    Res getResultSync() {
        using raw_res = my_std::remove_cvref_t<Res>;

        auto* typed_ptr = dynamic_cast<TaskResultBase<raw_res>*>(base_ptr_);

        if (typed_ptr == nullptr) {
            throw std::runtime_error("Неверный тип результата задачи");
        }

        if constexpr (my_std::is_lvalue_reference_v<Res>) {
            return typed_ptr->GetConstResult();
        } else {
            return typed_ptr->TakeResult();
        }
    }
    

    template<typename T>
    TFuture<T> getFutureResult() {
        using raw_t = my_std::remove_cvref_t<T>;

        auto* typed_ptr = dynamic_cast<TaskResultBase<raw_t>*>(base_ptr_);

        if (typed_ptr == nullptr) {
            throw std::runtime_error("Неверный тип результата задачи");
        }

        return TFuture<T>(typed_ptr);
    }

    template<typename Func>
    TTask apply(Func&& func);
};
#pragma once
#include "TTask.h"
#include "TaskModel.h"
#include "FunctionTraits.h"
#include "TypeTraits.h"
#include <vector>
#include <memory>
#include <utility>
#include <stdexcept>



class TTaskScheduler {
private:
    std::vector<std::unique_ptr<TaskBase>> tasks_;

public:
    TTaskScheduler() = default;

    TTaskScheduler(const TTaskScheduler&) = delete;
    TTaskScheduler& operator=(const TTaskScheduler&) = delete;

    TTaskScheduler(TTaskScheduler&&) = delete;
    TTaskScheduler& operator=(TTaskScheduler&&) = delete;


    template<typename Func, typename... Args>
    TTask add(Func&& func, Args&&... args) {
        auto new_task = std::make_unique<SomeTask<Func, Args...>>(std::forward<Func>(func), std::forward<Args>(args)...);

        auto* raw_ptr = new_task.get();
        tasks_.push_back(std::move(new_task));
        return TTask(raw_ptr, this);
    }

    void executeAll() {
        for (auto& task_ptr : tasks_) {
            task_ptr->CalculateSelf();
        }
    }
};





template<typename T>
struct task_future_type {
    using type = my_std::remove_cvref_t<T>;
};

template<typename T>
struct task_future_type<const T&> {
    using type = const T&;
};

template<typename T>
using task_future_t = typename task_future_type<T>::type;


template<typename Func>
TTask TTask::apply(Func&& func) {
    if (sheduler_ptr_ == nullptr) {
        throw std::runtime_error("Нельзя вызвать apply у пустой задачи");
    }

    using func_type = my_std::remove_cvref_t<Func>;
    using arg = typename function_traits<func_type>::argument_type;
    using future_type = task_future_t<arg>;

    return sheduler_ptr_->add(std::forward<Func>(func), getFutureResult<future_type>());
}
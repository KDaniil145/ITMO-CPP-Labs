#pragma once
#include "Optional.h"
#include <stdexcept>
#include <utility>


class TTaskScheduler;
class TTask;


class TaskBase {
protected:
    bool calculated_ = false;
    bool calculating_ = false;

public:
    virtual void CalculateSelf() = 0;

    bool IsCalculated() const { return calculated_; }
    bool IsCalculating() const { return calculating_; }

    virtual ~TaskBase() = default;
};


template<typename T>
class TaskResultBase : public TaskBase {
protected:
    Optional<T> result_;
    bool is_moved_ = false;

    template<typename U>
    void SaveResult(U&& value) {
        result_ = std::forward<U>(value);
    }

public:
    const T& GetConstResult() {
        if (is_moved_) {
            throw std::runtime_error("Владение было передано другому объекту");
        }

        CalculateSelf();
        return result_.value();
    }

    T TakeResult() {
        if (is_moved_) {
            throw std::runtime_error("Владение было передано другому объекту");
        }

        CalculateSelf();
        is_moved_ = true;

        return std::move(result_.value());
    }

    bool IsMoved() const { 
        return is_moved_; 
    }
};


template<>
class TaskResultBase<void> : public TaskBase {
protected:
    bool is_moved_ = false;

public:
    void GetConstResult() {
        if (is_moved_) {
            throw std::runtime_error("Владение было передано другому объекту");
        }

        CalculateSelf();
    }

    void TakeResult() {
        if (is_moved_) {
            throw std::runtime_error("Владение было передано другому объекту");
        }

        CalculateSelf();
        is_moved_ = true;
    }

    bool IsMoved() const { 
        return is_moved_; 
    }
};
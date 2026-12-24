#pragma once
#include "TaskDetails.h"


template<typename T>
class TFuture {
private:
    TaskResultBase<T>* base_ptr_ = nullptr;

public:
    TFuture(TaskResultBase<T>* base_ptr) 
    : base_ptr_(base_ptr) {}

    T get() {
        return base_ptr_->TakeResult();
    }
};

    
template<typename T>
class TFuture<const T&> {
private:
    TaskResultBase<T>* base_ptr_ = nullptr;

public:
    TFuture(TaskResultBase<T>* base_ptr)
    : base_ptr_(base_ptr) {}

    const T& get() {
        return base_ptr_->GetConstResult();
    }
};


template<>
class TFuture<void> {
private:
    TaskResultBase<void>* base_ptr_ = nullptr;

public:
    TFuture(TaskResultBase<void>* base_ptr)
    : base_ptr_(base_ptr) {}

    void get() {
        base_ptr_->TakeResult();
    }
};
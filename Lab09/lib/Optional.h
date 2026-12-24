#pragma once

template<typename T>
class Optional {
private:
    alignas (T) unsigned char data_[sizeof(T)];
    bool has_value_ = false;


    T* GetDataPtr() {
        return reinterpret_cast<T*>(data_);
    }
    const T* GetDataPtr() const {
        return reinterpret_cast<const T*>(data_);
    }

    void Clear() {
        if (has_value_) {
            GetDataPtr()->~T();
            has_value_ = false;
        }
    }

public:
    Optional() = default;

    ~Optional() {
        Clear();
    }

    Optional(const Optional& other) = delete;

    Optional& operator=(const Optional& other) = delete;

    template<typename U>
    Optional& operator=(U&& value) {
        Clear();
        new (data_) T(std::forward<U>(value));
        has_value_ = true;
        return *this;
    }

    
    T& operator*() {
        return *GetDataPtr();
    }
    const T& operator*() const {
        return *GetDataPtr();
    }
    T* operator->() {
        return GetDataPtr();
    }
    const T* operator->() const {
        return GetDataPtr();
    }

    T& value() {
        return *GetDataPtr();
    }
    const T& value() const {
        return *GetDataPtr();
    }

    bool HasValue() const {
        return has_value_;
    }
};
#pragma once
#include "DataStorage.h"


class MemoryGuard {
private:
    DataStorage& data_base_;
    size_t allocated_bytes_ = 0;
    bool committed_ = false;

public:
    MemoryGuard(DataStorage& db) 
    : data_base_(db) {}

    ~MemoryGuard() {
        if (!committed_ && allocated_bytes_ > 0) {
            data_base_.FreeMemory(allocated_bytes_);
        }
    }

    MemoryGuard(const MemoryGuard&) = delete;
    MemoryGuard(MemoryGuard&&) = delete;
    
    MemoryGuard& operator=(const MemoryGuard&) = delete;
    MemoryGuard& operator=(MemoryGuard&&) = delete;


    bool Allocate(size_t bytes) {
        if (data_base_.AllocateMemory(bytes)) {
            allocated_bytes_ += bytes;
            return true;
        }
        return false;
    }

    void Commit() {
        committed_ = true;
    }
};
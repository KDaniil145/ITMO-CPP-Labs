#pragma once
#include "Response.h"
#include <variant>
#include <string>
#include <list>
#include <unordered_map>
#include <optional>
#include <chrono>
#include <deque>
#include <unordered_set>
#include <span>


struct GeoPoint {
    double longitude;
    double latitude;
};


using StringType   = std::string;
using ListType     = std::deque<std::string>;
using SetType      = std::unordered_set<std::string>;
using GeoPointType = std::unordered_map<std::string, GeoPoint>;

using VariantDBType = std::variant<
                                   StringType,
                                   ListType,
                                   SetType,
                                   GeoPointType
                                  >;

struct Entry {
    VariantDBType value;
    std::optional<std::chrono::steady_clock::time_point> expires_time;
    size_t data_size;
};



template <typename ContainerType>
inline size_t EstimateElementsMemory(std::span<const std::string> args) {
    size_t total = 0;
    for (const auto& arg : args) {
        total += sizeof(std::string) + arg.size();
    }
    return total;
}

template <>
inline size_t EstimateElementsMemory<GeoPointType>(std::span<const std::string> args) {
    size_t total = 0;
    for (size_t i = 0; i < args.size(); i += 3) {
        if (i + 2 < args.size()) {
            total += sizeof(std::string) + args[i + 2].size() + sizeof(GeoPoint);
        }
    }
    return total;
}

inline size_t EstimateElementsMemory(const std::string& arg) {
    return sizeof(std::string) + arg.size();
}



class DataStorage {
    size_t used_memory_  = 0;
    std::optional<size_t> memory_limit_ = std::nullopt;
    std::unordered_map<std::string, Entry> data_;


    template<typename... Args>
    struct TypeOverload : Args... { using Args::operator()...; };

public:
    bool Exist(const std::string& key);
    bool Delete(const std::string& key);

    static size_t EstimateValueMemory(const VariantDBType& value);

    Entry* GetEntry(const std::string& key);
    std::vector<std::string> GetActiveKeys();

    void Clear() {
        data_.clear();
        used_memory_ = 0;
    }

    size_t Size() const {
        return data_.size();
    }

    void SetMemoryLimit(size_t bytes) {
        if (bytes == 0) {
            memory_limit_ = std::nullopt;
        } else {
            memory_limit_ = bytes;
        }
    }

    size_t GetMemoryLimit() const {
        return memory_limit_.value_or(0);
    }

    Entry* Put(const std::string& key, VariantDBType value) {
        auto [it, inserted] = data_.insert_or_assign(key, Entry{ std::move(value), std::nullopt, 0 });
        return &(it->second);
    }

    size_t GetNewKeyOverhead(const std::string& key) const { 
        return sizeof(Entry) + sizeof(std::string) + key.size();
    }

    void FreeMemory(size_t size) {
        used_memory_ = (size > used_memory_) ? 0 : used_memory_ - size;
    }

    bool CanInsertData(size_t inserting_size) const {
        if (!memory_limit_.has_value()) {
            return true;
        }

        if (used_memory_ > memory_limit_.value()) {
            return false;
        }

        return inserting_size <= memory_limit_.value() - used_memory_;
    }

    bool AllocateMemory(size_t allocated_memory) {
        if (!CanInsertData(allocated_memory)) {
            return false;
        }

        used_memory_ += allocated_memory;
        return true;
    }
};
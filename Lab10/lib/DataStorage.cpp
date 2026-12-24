#include "DataStorage.h"

#include <string>
#include <unordered_map>
#include <optional>
#include <chrono>


bool DataStorage::Delete(const std::string& key) {
    auto it = data_.find(key);

    if (it == data_.end()) {
        return false;
    }

    FreeMemory(it->second.data_size);
    
    data_.erase(it);

    return true;
}


bool DataStorage::Exist(const std::string& key) {
    auto it = data_.find(key);

    if (it == data_.end()) {
        return false;
    }

    if (it->second.expires_time.has_value()) {
        if (std::chrono::steady_clock::now() > it->second.expires_time.value()) {
            Delete(key);
            return false;
        }
    }

    return true;
}


Entry* DataStorage::GetEntry(const std::string& key) {
    auto it = data_.find(key);
    if (it == data_.end()) {
        return nullptr;
    }

    if (it->second.expires_time.has_value()) {
        if (std::chrono::steady_clock::now() > it->second.expires_time.value()) {
            Delete(key);
            return nullptr;
        }
    }

    return &(it->second);
}


std::vector<std::string> DataStorage::GetActiveKeys() {
    std::vector<std::string> active_keys;
    auto now = std::chrono::steady_clock::now();

    for (auto it = data_.begin(); it != data_.end(); ) {
        if (it->second.expires_time.has_value() && now > it->second.expires_time.value()) {
            FreeMemory(it->second.data_size);
            
            it = data_.erase(it); 
        } else {
            active_keys.push_back(it->first);
            ++it;
        }
    }

    return active_keys;
}


size_t DataStorage::EstimateValueMemory(const VariantDBType& value) {
    return std::visit(TypeOverload {
        [](const StringType& s) { 
            return sizeof(StringType) + s.size();
        },
        
        [](const ListType& list)   {
            size_t total = sizeof(ListType);

            for (const auto& string : list) {
                total += sizeof(std::string) + string.size();
            }

            return total;
        },
        
        [](const SetType& set)    {
            size_t total = sizeof(SetType);

            for (const auto& val : set) {
                total += sizeof(std::string) + val.size();
            }
            return total;
        },
        
        [](const GeoPointType& geo) {
            size_t total = sizeof(GeoPointType);

            for (const auto& [member, point] : geo) {
                total += sizeof(std::string) + member.size() + sizeof(GeoPoint);
            }

            return total;
        }
    }, value);
}
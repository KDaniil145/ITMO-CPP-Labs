#pragma once
#include "CommandRegister.h"
#include "DataStorage.h"
#include "Response.h"
#include <string>
#include <vector>


class DataBase {
    DataStorage data_storage_;
    CommandRegister command_register_;

    void RegisterBaseCommands();
    void RegisterStringCommands();
    void RegisterListCommands();
    void RegisterSetCommands();
    void RegisterGeoCommands();

public:
    DataBase();
    explicit DataBase(size_t max_memory);

    Response Execute(const std::string& command_name, const std::vector<std::string>& args);

    void SetMemoryLimit(size_t bytes) {
        data_storage_.SetMemoryLimit(bytes);
    }

    size_t GetMemoryLimit() const {
        return data_storage_.GetMemoryLimit();
    }

    DataStorage& GetStorage() {
        return data_storage_;
    }

    const DataStorage& GetStorage() const {
        return data_storage_;
    }
};

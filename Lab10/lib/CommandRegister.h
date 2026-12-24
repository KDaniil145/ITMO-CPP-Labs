#pragma once
#include "DataStorage.h"
#include "Response.h"
#include <unordered_map>
#include <vector>
#include <memory>
#include <string>
#include <functional>
#include <optional>



class CommandRegister {
    using FunctionalType = std::function<Response(DataStorage&, const std::vector<std::string>&)>;

    std::unordered_map<std::string, FunctionalType> commands_;

public:

    void Add(const std::string& name, const FunctionalType& command) {
        commands_[name] = command;
    }
    
    Response Execute(const std::string& name, DataStorage& data_base, const std::vector<std::string>& args) const {
        auto it = commands_.find(name);

        if (it == commands_.end()) {
            return Error{.message = "ERR unknown command '" + name + "'"};
        }

        return it->second(data_base, args);
    }
};
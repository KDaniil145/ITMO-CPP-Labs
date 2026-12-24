#include "CommandRegister.h"
#include "Response.h"
#include <unordered_map>
#include <vector>
#include <memory>
#include <string>
#include <functional>




void CommandRegister::Add(const std::string& name, const FunctionalType& command) {
    commands_[name] = command;
}

Response CommandRegister::Execute(const std::string& name, DataStorage& data_base, const std::vector<std::string>& args) const {
    auto it = commands_.find(name);

    if (it == commands_.end()) {
        return Error{.message = "There is no command with that name"};
    }

    return it->second(data_base, args);
}
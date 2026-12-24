#pragma once
#include "Response.h"
#include "DataBase.h"
#include <vector>
#include <string>

namespace inout_interface {
    namespace details {

        template<typename... Args>
        struct OverloadResponse : Args... {
            using Args::operator()...;
        };

        std::string RecursiveFormat(const Response& response, const std::string& prefix, const std::string& spaces);

        inline bool IsError(const Response& response) {
            return std::holds_alternative<Error>(response);
        }

    }

    inline std::string FormatResponse(const Response& response) {
        return details::RecursiveFormat(response, "", "");
    }

    void ParseInput(const std::string& input_line, std::string& out_command, std::vector<std::string>& out_args);
    void RunExcecutions(DataBase& data_base);
}

#include "DataBase.h"
#include "InOutInterface.h"

#include <cctype>
#include <iostream>
#include <optional>
#include <string>


std::optional<size_t> ParseMemorySuffix(std::string str) {
    for (char& c : str) {
        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    }

    size_t multiplier = 1;
    std::string num_part = str;

    if (str.ends_with("gb")) {
        multiplier = 1024ULL * 1024 * 1024;
        num_part = str.substr(0, str.size() - 2);

    } else if (str.ends_with("mb")) {
        multiplier = 1024ULL * 1024;
        num_part = str.substr(0, str.size() - 2);

    } else if (str.ends_with("kb")) {
        multiplier = 1024ULL;
        num_part = str.substr(0, str.size() - 2);

    } else if (str.ends_with("b")) {
        num_part = str.substr(0, str.size() - 1);
    }

    try {
        size_t pos = 0;
        size_t value = std::stoull(num_part, &pos);

        if (pos != num_part.size()) {
            return std::nullopt;
        }

        return value * multiplier;

    } catch (...) {
        return std::nullopt;
    }
}


int main(int argc, char** argv) {
    DataBase data_base;

    if (argc == 3) {
        std::string option = argv[1];

        if (option != "--maxmemory") {
            std::cerr << "ERR unknown option '" << option << "'\n";
            return 1;
        }

        std::optional<size_t> memory_limit = ParseMemorySuffix(argv[2]);

        if (!memory_limit.has_value()) {
            std::cerr << "ERR invalid maxmemory value\n";
            return 1;
        }

        data_base.SetMemoryLimit(memory_limit.value());

    } else if (argc != 1) {
        std::cerr << "ERR wrong number of arguments\n";
        return 1;
    }

    inout_interface::RunExcecutions(data_base);

    return 0;
}
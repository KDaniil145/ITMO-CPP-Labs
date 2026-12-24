#include "Commands.h"
#include "Response.h"
#include "DataStorage.h"
#include "MemoryGuard.h"
#include "InOutInterface.h"
#include <vector>
#include <string>
#include <variant>
#include <span>
#include <cctype>
#include <algorithm>
#include <cmath>
#include <optional>
#include <expected>
#include <stdexcept>



namespace {
    bool WildcardMatch(const char* pattern, const char* str) {
        while (*pattern) {
            if (*pattern == '*') {
                if (!pattern[1]) {
                    return true;
                }

                while (*str) {
                    if (WildcardMatch(pattern + 1, str)) {
                        return true;
                    }
                    str++;
                }

                return false;

            } else if (*pattern == '?' || *pattern == *str) {
                pattern++;
                str++;

            } else {
                return false;
            }
        }

        return *str == '\0';
    }


    enum ParseError {
        NotInteger,
        NotDouble,
        OutOfRange,
        NegativeValue,
        UnknownUnit
    };

    Response IntegerParseErrorToResponse(ParseError error) {
        if (error == NegativeValue) {
            return Error{"ERR value is out of range, must be positive"};
        }

        return Error{"ERR value is not an integer or out of range"};
    }

    Response DoubleParseErrorToResponse(ParseError) {
        return Error{"ERR value is not a valid float"};
    }

    Response UnitParseErrorToResponse(ParseError) {
        return Error{"ERR unsupported unit provided. Please use m, km, ft, mi"};
    }

    std::expected<long long, ParseError> ToLongLong(const std::string& str) {
        try {
            size_t pos = 0;
            long long value = std::stoll(str, &pos);

            if (pos != str.size()) {
                return std::unexpected(NotInteger);
            }

            return value;

        } catch (const std::out_of_range&) {
            return std::unexpected(OutOfRange);

        } catch (...) {
            return std::unexpected(NotInteger);
        }
    }

    std::expected<long long, ParseError> ToNonNegativeLongLong(const std::string& str) {
        std::expected<long long, ParseError> result = ToLongLong(str);

        if (!result.has_value()) {
            return std::unexpected(result.error());
        }

        if (result.value() < 0) {
            return std::unexpected(NegativeValue);
        }

        return result.value();
    }

    std::expected<double, ParseError> ToDouble(const std::string& str) {
        try {
            size_t pos = 0;
            double value = std::stod(str, &pos);

            if (pos != str.size()) {
                return std::unexpected(NotDouble);
            }

            if (!std::isfinite(value)) {
                return std::unexpected(NotDouble);
            }

            return value;

        } catch (const std::out_of_range&) {
            return std::unexpected(OutOfRange);

        } catch (...) {
            return std::unexpected(NotDouble);
        }
    }

    std::expected<size_t, ParseError> ParseMemorySuffix(std::string str) {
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

        std::expected<long long, ParseError> result = ToNonNegativeLongLong(num_part);
        if (!result.has_value()) {
            return std::unexpected(result.error());
        }

        return result.value() * multiplier;
    }



    std::string ToUpperString(std::string str) {
        for (char& c : str) {
            c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
        }
        return str;
    }

    std::string FormatDouble(double value) {
        std::string res = std::to_string(value);

        while (!res.empty() && res.back() == '0') {
            res.pop_back();
        }

        if (!res.empty() && res.back() == '.') {
            res.pop_back();
        }

        if (res.empty()) {
            return "0";
        }

        return res;
    }

    std::expected<double, ParseError> UnitToKmMultiplier(const std::string& raw_unit) {
        std::string unit = raw_unit;
        for (char& c : unit) {
            c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        }

        if (unit == "km") {
            return 1.0;
        }
        if (unit == "m") {
            return 0.001;
        }
        if (unit == "mi") {
            return 1.609344;
        }
        if (unit == "ft") {
            return 0.0003048;
        }

        return std::unexpected(UnknownUnit);
    }

    std::expected<double, ParseError> KmToUnitMultiplier(const std::string& raw_unit) {
        std::string unit = raw_unit;
        for (char& c : unit) {
            c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        }

        if (unit == "km") {
            return 1.0;
        }
        if (unit == "m") {
            return 1000.0;
        }
        if (unit == "mi") {
            return 1.0 / 1.609344;
        }
        if (unit == "ft") {
            return 1.0 / 0.0003048;
        }

        return std::unexpected(UnknownUnit);
    }

    double DegreesToRadians(double degrees) {
        constexpr double pi = 3.14159265358979323846;
        return degrees * pi / 180.0;
    }

    double HaversineDistanceKm(const GeoPoint& first, const GeoPoint& second) {
        constexpr double earth_radius = 6372.8;

        double latitude_diff = DegreesToRadians(second.latitude - first.latitude);
        double longitude_diff = DegreesToRadians(second.longitude - first.longitude);
        double first_latitude = DegreesToRadians(first.latitude);
        double second_latitude = DegreesToRadians(second.latitude);

        double sin_latitude = std::sin(latitude_diff / 2.0);
        double sin_longitude = std::sin(longitude_diff / 2.0);

        double haversine = sin_latitude * sin_latitude +
                           std::cos(first_latitude) * std::cos(second_latitude) *
                           sin_longitude * sin_longitude;

        double angle = 2.0 * std::asin(std::sqrt(haversine));
        return earth_radius * angle;
    }

    size_t EstimateGeoPointMemory(const std::string& member) {
        return sizeof(std::string) + member.size() + sizeof(GeoPoint);
    }
}


Response ExecuteType(DataStorage& db, const std::vector<std::string>& args) {
    if (args.size() != 1) {
        return Error{"ERR wrong number of arguments for 'type' command"};
    }

    Entry* value = db.GetEntry(args[0]);

    if (!value) {
        return SimpleString{"none"}; 
    }

    return std::visit(
        inout_interface::details::OverloadResponse{
            [](const StringType&) { return SimpleString{"string"}; },

            [](const ListType&) { return SimpleString{"list"}; },

            [](const SetType&) { return SimpleString{"set"}; },

            [](const GeoPointType&) { return SimpleString{"zset"}; }

        }, value->value
    );
}

Response ExecuteDel(DataStorage& db, const std::vector<std::string>& args) {
    if (args.empty()) {
        return Error{"ERR wrong number of arguments for 'del' command"};
    }

    size_t total = 0;
    for (const auto& key : args) {
        if (db.Delete(key)) {
            ++total;
        }
    }

    return Number{static_cast<long long>(total)}; 
}

Response ExecuteExists(DataStorage& db, const std::vector<std::string>& args) {
    if (args.empty()) {
        return Error{"ERR wrong number of arguments for 'exists' command"};
    }

    size_t total = 0;
    for (const auto& key : args) {
        if (db.Exist(key)) {
            ++total;
        }
    }
    
    return Number{static_cast<long long>(total)}; 
}

Response ExecuteKeys(DataStorage& db, const std::vector<std::string>& args) {
    if (args.size() != 1) {
        return Error{"ERR wrong number of arguments for 'keys' command"};
    }

    const std::string& pattern = args[0];
    std::vector<std::string> active_keys = db.GetActiveKeys();
    std::vector<ArrayHelper> matched_keys;

    for (const auto& key : active_keys) {
        if (WildcardMatch(pattern.c_str(), key.c_str())) {
            matched_keys.push_back(ArrayHelper{BulkString{key}});
        }
    }

    return Array{matched_keys};
}

Response ExecuteFlushDB(DataStorage& db, const std::vector<std::string>& args) {
    if (!args.empty()) {
        return Error{"ERR wrong number of arguments for 'flushdb' command"};
    }

    db.Clear();
    return SimpleString{"OK"};
}

Response ExecuteConfigSet(DataStorage& db, const std::span<const std::string>& args) {
    if (args.size() != 2) {
        return Error{"ERR wrong number of arguments for 'config set' command"};
    }

    std::string parameter = ToUpperString(args[0]);

    if (parameter != "MAXMEMORY") {
        return Error{"ERR unknown config parameter '" + args[0] + "'"};
    }

    std::expected<size_t, ParseError> bytes = ParseMemorySuffix(args[1]);
    if (!bytes.has_value()) {
        return IntegerParseErrorToResponse(bytes.error());
    }

    db.SetMemoryLimit(bytes.value());

    return SimpleString{"OK"};
}

Response ExecuteConfigGet(DataStorage& db, const std::span<const std::string>& args) {
    if (args.size() != 1) {
        return Error{"ERR wrong number of arguments for 'config get' command"};
    }

    std::string parameter = ToUpperString(args[0]);

    if (parameter != "MAXMEMORY") {
        return Error{"ERR unknown config parameter '" + args[0] + "'"};
    }

    std::vector<ArrayHelper> result;
    result.push_back(ArrayHelper{BulkString{"maxmemory"}});
    result.push_back(ArrayHelper{BulkString{std::to_string(db.GetMemoryLimit())}});

    return Array{result};
}

Response ExecuteConfig(DataStorage& db, const std::vector<std::string>& args) {
    if (args.size() < 2) {
        return Error{"ERR wrong number of arguments for 'config' command"};
    }

    std::string sub_command = ToUpperString(args[0]);

    if (sub_command == "SET") {
        std::span<const std::string> sub_args(args.begin() + 1, args.end());
        return ExecuteConfigSet(db, sub_args);
    }

    if (sub_command == "GET") {
        std::span<const std::string> sub_args(args.begin() + 1, args.end());
        return ExecuteConfigGet(db, sub_args);
    }

    return Error{"ERR unknown subcommand '" + args[0] + "' for 'CONFIG'"};
}

Response ExecuteDBSize(DataStorage& db, const std::vector<std::string>& args) {
    if (!args.empty()) {
        return Error{"ERR wrong number of arguments for 'dbsize' command"};
    }

    return Number{static_cast<long long>(db.Size())};
}

Response ExecuteMemoryUsage(DataStorage& db, const std::span<const std::string>& args) {
    if (args.size() != 1) {
        return Error{"ERR wrong number of arguments for 'memory usage' command"};
    }

    Entry* value = db.GetEntry(args[0]);

    if (!value) {
        return Nil{};
    }

    return Number{static_cast<long long>(value->data_size)};
}

Response ExecuteMemory(DataStorage& db, const std::vector<std::string>& args) { 
    if (args.empty()) {
        return Error{"ERR wrong number of arguments for 'memory' command"};
    }

    std::string sub_command = ToUpperString(args[0]);

    if (sub_command == "USAGE") {
        std::span<const std::string> sub_args(args.begin() + 1, args.end());
        return ExecuteMemoryUsage(db, sub_args);
    }

    return Error{"ERR unknown subcommand '" + args[0] + "' for 'MEMORY'"};
}


namespace {

    long long NormalizeIndex(long long index, long long size) {
        if (index < 0) {
            return size + index;
        } 
        return index;
    }

    Response ExecutePush(DataStorage& db, const std::vector<std::string>& args, bool push_front) {
        if (args.size() < 2) {
            return Error{"ERR wrong number of arguments for 'push' command"};
        }

        const std::string& key = args[0];
        
        std::span<const std::string> members(args.begin() + 1, args.end());

        size_t elements_memory = EstimateElementsMemory<ListType>(members);
        
        Entry* entry = db.GetEntry(key);
        bool is_new = (entry == nullptr);
        size_t total_memory = elements_memory;

        if (is_new) {
            total_memory += db.GetNewKeyOverhead(key) + sizeof(ListType);
        }
        else if (!std::holds_alternative<ListType>(entry->value)) {
            return Error{"WRONGTYPE Operation against a key holding the wrong kind of value"};
        }

        MemoryGuard guard(db);
        if (!guard.Allocate(total_memory)) {
            return Error{"OOM command not allowed when used memory > 'maxmemory'"};
        }

        if (is_new) {
            ListType new_list;

            for (const auto& val : members) {
                if (push_front) {
                    new_list.push_front(val);
                } else {
                    new_list.push_back(val);
                }
            }

            entry = db.Put(key, std::move(new_list));
            entry->data_size = total_memory;
        } else {
            ListType& list = std::get<ListType>(entry->value);
            size_t inserted_count = 0;

            try {
                for (const auto& val : members) {
                    if (push_front) {
                        list.push_front(val);
                    } else {
                        list.push_back(val);
                    }
                    ++inserted_count;
                }
            } catch (...) {
                while (inserted_count > 0) {
                    if (push_front) {
                        list.pop_front();
                    } else {
                        list.pop_back();
                    }
                    --inserted_count;
                }
                throw;
            }

            entry->data_size += total_memory;
        }
        
        guard.Commit();

        ListType& list = std::get<ListType>(entry->value);
        return Number{static_cast<long long>(list.size())};
    }

    Response ExecutePop(DataStorage& db, const std::vector<std::string>& args, bool pop_front) {
        if (args.empty() || args.size() > 2) {
            return Error{"ERR wrong number of arguments for 'pop' command"};
        }

        const std::string& key = args[0];
        size_t count = 1;
        bool has_count = (args.size() == 2);

        if (has_count) {
            std::expected<long long, ParseError> parsed_count = ToNonNegativeLongLong(args[1]);
            if (!parsed_count.has_value()) {
                return IntegerParseErrorToResponse(parsed_count.error());
            }

            count = parsed_count.value();
        }

        Entry* entry = db.GetEntry(key);
        if (!entry) {
            return Nil{};
        }

        if (!std::holds_alternative<ListType>(entry->value)) {
            return Error{"WRONGTYPE Operation against a key holding the wrong kind of value"};
        }

        ListType& list = std::get<ListType>(entry->value);

        if (list.empty()) {
            return Nil{};
        }

        size_t actual_pop = std::min(count, list.size());
        std::vector<ArrayHelper> popped_elements;
        popped_elements.reserve(actual_pop);

        size_t freed_memory = 0;
        for (size_t i = 0; i < actual_pop; ++i) {
            std::string val = std::move(pop_front ? list.front() : list.back());
            
            if (pop_front) {
                list.pop_front();
            } else {
                list.pop_back();
            }
            
            freed_memory += sizeof(std::string) + val.size();
            popped_elements.push_back(ArrayHelper{BulkString{std::move(val)}});
        }

        db.FreeMemory(freed_memory);
        entry->data_size -= freed_memory;

        if (list.empty()) {
            db.Delete(key);
        }

        if (!has_count) {
            return std::get<BulkString>(popped_elements[0].response);
        }

        return Array{popped_elements};
    }


}


Response ExecuteLpush(DataStorage& db, const std::vector<std::string>& args) {
    return ExecutePush(db, args, true);
}

Response ExecuteRpush(DataStorage& db, const std::vector<std::string>& args) {
    return ExecutePush(db, args, false);
}

Response ExecuteLpop(DataStorage& db, const std::vector<std::string>& args) {
    return ExecutePop(db, args, true);
}

Response ExecuteRpop(DataStorage& db, const std::vector<std::string>& args) {
    return ExecutePop(db, args, false);
}

Response ExecuteLlen(DataStorage& db, const std::vector<std::string>& args) {
    if (args.size() != 1) {
        return Error{"ERR wrong number of arguments for 'llen' command"};
    }

    const std::string& key = args[0];
    Entry* entry = db.GetEntry(key);

    if (!entry) {
        return Number{0};
    }

    if (!std::holds_alternative<ListType>(entry->value)) {
        return Error{"WRONGTYPE Operation against a key holding the wrong kind of value"};
    }

    const ListType& list = std::get<ListType>(entry->value);

    return Number{static_cast<long long>(list.size())};
}

Response ExecuteLindex(DataStorage& db, const std::vector<std::string>& args) {
    if (args.size() != 2) {
        return Error{"ERR wrong number of arguments for 'lindex' command"};
    }

    const std::string& key = args[0];
    long long raw_index = 0;

    std::expected<long long, ParseError> parsed_index = ToLongLong(args[1]);
    if (!parsed_index.has_value()) {
        return IntegerParseErrorToResponse(parsed_index.error());
    }

    raw_index = parsed_index.value();

    Entry* entry = db.GetEntry(key);
    if (!entry) {
        return Nil{};
    }

    if (!std::holds_alternative<ListType>(entry->value)) {
        return Error{"WRONGTYPE Operation against a key holding the wrong kind of value"};
    }

    const ListType& list = std::get<ListType>(entry->value);
    long long index = NormalizeIndex(raw_index, list.size());
    long long list_size = list.size();
    
    if (index < 0 || index >= list_size) {
        return Nil{};
    }
    
    return BulkString{list[index]};
}

Response ExecuteLrange(DataStorage& db, const std::vector<std::string>& args) {
    if (args.size() != 3) {
        return Error{"ERR wrong number of arguments for 'lrange' command"};
    }

    const std::string& key = args[0];
    long long raw_start = 0;
    long long raw_stop = 0;

    std::expected<long long, ParseError> parsed_start = ToLongLong(args[1]);
    std::expected<long long, ParseError> parsed_stop = ToLongLong(args[2]);

    if (!parsed_start.has_value()) {
        return IntegerParseErrorToResponse(parsed_start.error());
    }
    if (!parsed_stop.has_value()) {
        return IntegerParseErrorToResponse(parsed_stop.error());
    }

    raw_start = parsed_start.value();
    raw_stop = parsed_stop.value();

    Entry* entry = db.GetEntry(key);
    if (!entry) {
        return Array{};
    }

    if (!std::holds_alternative<ListType>(entry->value)) {
        return Error{"WRONGTYPE Operation against a key holding the wrong kind of value"};
    }

    const ListType& list = std::get<ListType>(entry->value);

    if (list.empty()) {
        return Array{};
    }

    long long list_size = list.size();
    long long start = NormalizeIndex(raw_start, list_size);
    long long stop = NormalizeIndex(raw_stop, list_size);


    if (start < 0) {
        start = 0;
    }
    if (stop >= list_size) {
        stop = list_size - 1;
    }

    if (start > stop || start >= list_size) {
        return Array{};
    }

    std::vector<ArrayHelper> range_elements;
    range_elements.reserve(stop - start + 1);

    for (long long i = start; i <= stop; ++i) {
        range_elements.push_back(ArrayHelper{BulkString{list[i]}});
    }

    return Array{range_elements};
}

Response ExecuteLset(DataStorage& db, const std::vector<std::string>& args) {
    if (args.size() != 3) {
        return Error{"ERR wrong number of arguments for 'lset' command"};
    }

    const std::string& key = args[0];
    long long raw_index = 0;
    const std::string& value = args[2];

    std::expected<long long, ParseError> parsed_index = ToLongLong(args[1]);
    if (!parsed_index.has_value()) {
        return IntegerParseErrorToResponse(parsed_index.error());
    }

    raw_index = parsed_index.value();

    Entry* entry = db.GetEntry(key);
    if (!entry) {
        return Error{"ERR no such key"};
    }

    if (!std::holds_alternative<ListType>(entry->value)) {
        return Error{"WRONGTYPE Operation against a key holding the wrong kind of value"};
    }

    ListType& list = std::get<ListType>(entry->value);
    long long index = NormalizeIndex(raw_index, list.size());
    long long list_size = list.size();
    
    if (index < 0 || index >= list_size) {
        return Error{"ERR index out of range"};
    }

    size_t new_memory = value.size();
    size_t old_memory = list[index].size();

    MemoryGuard guard(db);
    size_t needed = 0;

    if (new_memory > old_memory) {
        needed = new_memory - old_memory;

        if (!guard.Allocate(needed)) {
            return Error{"OOM command not allowed when used memory > 'maxmemory'"};
        }
    }

    list[index] = value;

    if (new_memory > old_memory) {
        entry->data_size += needed;
    } else {
        size_t diff = old_memory - new_memory;
        db.FreeMemory(diff);
        entry->data_size -= diff;
    }

    guard.Commit();

    return SimpleString{"OK"};
}

Response ExecuteLinsert(DataStorage& db, const std::vector<std::string>& args) {
    if (args.size() != 4) {
        return Error{"ERR wrong number of arguments for 'linsert' command"};
    }

    const std::string& key = args[0];
    std::string direction = ToUpperString(args[1]);
    const std::string& pivot = args[2];
    const std::string& value = args[3];


    bool before = false;
    if (direction == "BEFORE") {
        before = true;

    } else if (direction == "AFTER") {
        before = false;

    } else {
        return Error{"ERR syntax error"};
    }


    Entry* entry = db.GetEntry(key);
    if (!entry) {
        return Number{0};
    }

    if (!std::holds_alternative<ListType>(entry->value)) {
        return Error{"WRONGTYPE Operation against a key holding the wrong kind of value"};
    }

    ListType& list = std::get<ListType>(entry->value);
    auto it = std::find(list.begin(), list.end(), pivot);
    
    if (it == list.end()) {
        return Number{-1}; 
    }

    size_t mem_needed = sizeof(std::string) + value.size();
    MemoryGuard guard(db);

    if (!guard.Allocate(mem_needed)) {
        return Error{"OOM command not allowed when used memory > 'maxmemory'"};
    }

    if (before) {
        list.insert(it, value);
    } else {
        list.insert(it + 1, value);
    }

    entry->data_size += mem_needed;
    guard.Commit();

    return Number{static_cast<long long>(list.size())};
}


Response ExecuteSet(DataStorage& db, const std::vector<std::string>& args) {
    if (args.size() != 2) {
        return Error{"ERR wrong number of arguments for 'set' command"};
    }

    const std::string& key = args[0];
    const std::string& val = args[1];

    Entry* old_entry = db.GetEntry(key);
    StringType new_value = val;
    size_t new_memory = DataStorage::EstimateValueMemory(val);

    MemoryGuard guard(db);

    if (old_entry) {
        size_t old_memory = DataStorage::EstimateValueMemory(old_entry->value);
        size_t needed = 0;

        if (new_memory > old_memory) {
            needed = new_memory - old_memory;

            if (!guard.Allocate(needed)) {
                return Error{"OOM command not allowed when used memory > 'maxmemory'"};
            }
        }

        old_entry->value = std::move(new_value);
        old_entry->expires_time = std::nullopt;

        if (new_memory > old_memory) {
            old_entry->data_size += needed;
        } else {
            size_t diff = old_memory - new_memory;
            db.FreeMemory(diff);
            old_entry->data_size -= diff;
        }
        
        guard.Commit();
    } else {
        size_t needed = db.GetNewKeyOverhead(key) + new_memory;

        if (!guard.Allocate(needed)) {
            return Error{"OOM command not allowed when used memory > 'maxmemory'"};
        }
        
        Entry* new_entry = db.Put(key, std::move(new_value));
        new_entry->data_size = needed;
        
        guard.Commit();
    }

    return SimpleString{"OK"};
}

Response ExecuteGet(DataStorage& db, const std::vector<std::string>& args) {
    if (args.size() != 1) {
        return Error{"ERR wrong number of arguments for 'get' command"};
    }

    const std::string& key = args[0];
    Entry* entry = db.GetEntry(key);

    if (!entry) {
        return Nil{};
    }

    if (!std::holds_alternative<StringType>(entry->value)) {
        return Error{"WRONGTYPE Operation against a key holding the wrong kind of value"};
    }

    return BulkString{std::get<StringType>(entry->value)};
}

Response ExecuteStrlen(DataStorage& db, const std::vector<std::string>& args) {
    if (args.size() != 1) {
        return Error{"ERR wrong number of arguments for 'strlen' command"};
    }

    const std::string& key = args[0];
    Entry* entry = db.GetEntry(key);

    if (!entry) {
        return Number{0};
    }

    if (!std::holds_alternative<StringType>(entry->value)) {
        return Error{"WRONGTYPE Operation against a key holding the wrong kind of value"};
    }

    return Number{static_cast<long long>(std::get<StringType>(entry->value).size())};
}

Response ExecuteAppend(DataStorage& db, const std::vector<std::string>& args) {
    if (args.size() != 2) {
        return Error{"ERR wrong number of arguments for 'append' command"};
    }

    const std::string& key = args[0];
    const std::string& value_to_append = args[1];

    Entry* entry = db.GetEntry(key);

    if (!entry) {
        size_t new_memory = db.GetNewKeyOverhead(key) + DataStorage::EstimateValueMemory(value_to_append);
        StringType new_value = value_to_append;
        
        MemoryGuard guard(db);
        if (!guard.Allocate(new_memory)) {
            return Error{"OOM command not allowed when used memory > 'maxmemory'"};
        }

        Entry* new_entry = db.Put(key, std::move(new_value));
        new_entry->data_size = new_memory;
        guard.Commit();

        return Number{static_cast<long long>(value_to_append.size())};
    }

    if (!std::holds_alternative<StringType>(entry->value)) {
        return Error{"WRONGTYPE Operation against a key holding the wrong kind of value"};
    }

    StringType& str = std::get<StringType>(entry->value);

    size_t needed = value_to_append.size();

    MemoryGuard guard(db);

    if (needed > 0 && !guard.Allocate(needed)) {
        return Error{"OOM command not allowed when used memory > 'maxmemory'"};
    }

    str += value_to_append;
    entry->data_size += needed;

    guard.Commit();

    return Number{static_cast<long long>(str.size())};
}

Response ExecuteExpire(DataStorage& db, const std::vector<std::string>& args) {
    if (args.size() != 2) {
        return Error{"ERR wrong number of arguments for 'expire' command"};
    }

    const std::string& key = args[0];
    long long seconds = 0;

    std::expected<long long, ParseError> parsed_seconds = ToLongLong(args[1]);
    if (!parsed_seconds.has_value()) {
        return IntegerParseErrorToResponse(parsed_seconds.error());
    }

    seconds = parsed_seconds.value();

    Entry* entry = db.GetEntry(key);

    if (!entry) {
        return Number{0};
    }

    if (seconds <= 0) {
        db.Delete(key);
        return Number{1};
    }

    auto expire_time = std::chrono::steady_clock::now() + std::chrono::seconds(seconds);
    entry->expires_time = expire_time;

    return Number{1};
}

Response ExecuteTtl(DataStorage& db, const std::vector<std::string>& args) {
    if (args.size() != 1) {
        return Error{"ERR wrong number of arguments for 'ttl' command"};
    }

    const std::string& key = args[0];
    Entry* entry = db.GetEntry(key);

    if (!entry) {
        return Number{-2};
    }

    if (!entry->expires_time.has_value()) {
        return Number{-1};
    }

    auto now = std::chrono::steady_clock::now();
    
    if (now >= *entry->expires_time) {
        return Number{-2}; 
    }

    auto remaining = std::chrono::duration_cast<std::chrono::seconds>(*entry->expires_time - now).count();
    
    return Number{remaining};
}


namespace {

    Response GetSetOrEmpty(DataStorage& db, const std::string& key, const SetType*& set) {
        Entry* entry = db.GetEntry(key);

        if (!entry) {
            set = nullptr;
            return SimpleString{"OK"};
        }

        if (!std::holds_alternative<SetType>(entry->value)) {
            return Error{"WRONGTYPE Operation against a key holding the wrong kind of value"};
        }

        set = &std::get<SetType>(entry->value);
        return SimpleString{"OK"};
    }

}

Response ExecuteSadd(DataStorage& db, const std::vector<std::string>& args) {
    if (args.size() < 2) {
        return Error{"ERR wrong number of arguments for 'sadd' command"};
    }

    const std::string& key = args[0];
    std::span<const std::string> members(args.begin() + 1, args.end());

    Entry* entry = db.GetEntry(key);
    bool is_new = (entry == nullptr);

    if (!is_new && !std::holds_alternative<SetType>(entry->value)) {
        return Error{"WRONGTYPE Operation against a key holding the wrong kind of value"};
    }

    size_t total_memory = 0;
    size_t new_members_count = 0;
    SetType used_members;

    if (is_new) {
        total_memory += db.GetNewKeyOverhead(key) + sizeof(SetType);

        for (const auto& member : members) {
            if (used_members.insert(member).second) {
                total_memory += sizeof(std::string) + member.size();
                ++new_members_count;
            }
        }

    } else {
        const SetType& set = std::get<SetType>(entry->value);

        for (const auto& member : members) {
            if (!set.contains(member) && used_members.insert(member).second) {
                total_memory += sizeof(std::string) + member.size();
                ++new_members_count;
            }
        }
    }

    MemoryGuard guard(db);
    if (!guard.Allocate(total_memory)) {
        return Error{"OOM command not allowed when used memory > 'maxmemory'"};
    }

    if (is_new) {
        entry = db.Put(key, std::move(used_members));
        entry->data_size = total_memory;
    } else {
        SetType& set = std::get<SetType>(entry->value);

        try {
            for (const auto& member : used_members) {
                set.insert(member);
            }
        } catch (...) {
            for (const auto& member : used_members) {
                set.erase(member);
            }
            throw;
        }

        entry->data_size += total_memory;
    }

    guard.Commit();

    return Number{static_cast<long long>(new_members_count)};
}

Response ExecuteSrem(DataStorage& db, const std::vector<std::string>& args) {
    if (args.size() < 2) {
        return Error{"ERR wrong number of arguments for 'srem' command"};
    }

    const std::string& key = args[0];
    Entry* entry = db.GetEntry(key);

    if (!entry) {
        return Number{0};
    }

    if (!std::holds_alternative<SetType>(entry->value)) {
        return Error{"WRONGTYPE Operation against a key holding the wrong kind of value"};
    }

    SetType& set = std::get<SetType>(entry->value);
    size_t removed_count = 0;
    size_t freed_memory = 0;

    for (size_t i = 1; i < args.size(); ++i) {
        auto it = set.find(args[i]);

        if (it != set.end()) {
            freed_memory += sizeof(std::string) + it->size();
            set.erase(it);
            ++removed_count;
        }
    }

    db.FreeMemory(freed_memory);
    entry->data_size -= freed_memory;

    if (set.empty()) {
        db.Delete(key);
    }

    return Number{static_cast<long long>(removed_count)};
}

Response ExecuteSismember(DataStorage& db, const std::vector<std::string>& args) {
    if (args.size() != 2) {
        return Error{"ERR wrong number of arguments for 'sismember' command"};
    }

    Entry* entry = db.GetEntry(args[0]);

    if (!entry) {
        return Number{0};
    }

    if (!std::holds_alternative<SetType>(entry->value)) {
        return Error{"WRONGTYPE Operation against a key holding the wrong kind of value"};
    }

    const SetType& set = std::get<SetType>(entry->value);
    return Number{set.contains(args[1]) ? 1 : 0};
}

Response ExecuteSmembers(DataStorage& db, const std::vector<std::string>& args) {
    if (args.size() != 1) {
        return Error{"ERR wrong number of arguments for 'smembers' command"};
    }

    Entry* entry = db.GetEntry(args[0]);

    if (!entry) {
        return Array{};
    }

    if (!std::holds_alternative<SetType>(entry->value)) {
        return Error{"WRONGTYPE Operation against a key holding the wrong kind of value"};
    }

    const SetType& set = std::get<SetType>(entry->value);
    std::vector<ArrayHelper> members;
    members.reserve(set.size());

    for (const auto& member : set) {
        members.push_back(ArrayHelper{BulkString{member}});
    }

    return Array{members};
}

Response ExecuteScard(DataStorage& db, const std::vector<std::string>& args) {
    if (args.size() != 1) {
        return Error{"ERR wrong number of arguments for 'scard' command"};
    }

    Entry* entry = db.GetEntry(args[0]);

    if (!entry) {
        return Number{0};
    }

    if (!std::holds_alternative<SetType>(entry->value)) {
        return Error{"WRONGTYPE Operation against a key holding the wrong kind of value"};
    }

    const SetType& set = std::get<SetType>(entry->value);
    return Number{static_cast<long long>(set.size())};
}

Response ExecuteSunion(DataStorage& db, const std::vector<std::string>& args) {
    if (args.empty()) {
        return Error{"ERR wrong number of arguments for 'sunion' command"};
    }

    SetType result;

    for (const auto& key : args) {
        const SetType* set = nullptr;
        Response set_response = GetSetOrEmpty(db, key, set);

        if (std::holds_alternative<Error>(set_response)) {
            return set_response;
        }

        if (!set) {
            continue;
        }

        for (const auto& member : *set) {
            result.insert(member);
        }
    }

    std::vector<ArrayHelper> members;
    members.reserve(result.size());

    for (const auto& member : result) {
        members.push_back(ArrayHelper{BulkString{member}});
    }

    return Array{members};
}

Response ExecuteSinter(DataStorage& db, const std::vector<std::string>& args) {
    if (args.empty()) {
        return Error{"ERR wrong number of arguments for 'sinter' command"};
    }

    const SetType* first_set = nullptr;
    Response first_response = GetSetOrEmpty(db, args[0], first_set);

    if (std::holds_alternative<Error>(first_response)) {
        return first_response;
    }

    if (!first_set) {
        return Array{};
    }

    SetType result = *first_set;

    for (size_t i = 1; i < args.size(); ++i) {
        const SetType* current_set = nullptr;
        Response current_response = GetSetOrEmpty(db, args[i], current_set);

        if (std::holds_alternative<Error>(current_response)) {
            return current_response;
        }

        if (!current_set) {
            return Array{};
        }

        for (auto it = result.begin(); it != result.end(); ) {
            if (!current_set->contains(*it)) {
                it = result.erase(it);
            } else {
                ++it;
            }
        }
    }

    std::vector<ArrayHelper> members;
    members.reserve(result.size());

    for (const auto& member : result) {
        members.push_back(ArrayHelper{BulkString{member}});
    }

    return Array{members};
}

Response ExecuteSdiff(DataStorage& db, const std::vector<std::string>& args) {
    if (args.empty()) {
        return Error{"ERR wrong number of arguments for 'sdiff' command"};
    }

    const SetType* first_set = nullptr;
    Response first_response = GetSetOrEmpty(db, args[0], first_set);

    if (std::holds_alternative<Error>(first_response)) {
        return first_response;
    }

    if (!first_set) {
        return Array{};
    }

    SetType result = *first_set;

    for (size_t i = 1; i < args.size(); ++i) {
        const SetType* current_set = nullptr;
        Response current_response = GetSetOrEmpty(db, args[i], current_set);

        if (std::holds_alternative<Error>(current_response)) {
            return current_response;
        }

        if (!current_set) {
            continue;
        }

        for (const auto& member : *current_set) {
            result.erase(member);
        }
    }

    std::vector<ArrayHelper> members;
    members.reserve(result.size());

    for (const auto& member : result) {
        members.push_back(ArrayHelper{BulkString{member}});
    }

    return Array{members};
}

Response ExecuteSmove(DataStorage& db, const std::vector<std::string>& args) {
    if (args.size() != 3) {
        return Error{"ERR wrong number of arguments for 'smove' command"};
    }

    const std::string& source_key = args[0];
    const std::string& destination_key = args[1];
    const std::string& member = args[2];

    Entry* source_entry = db.GetEntry(source_key);

    if (!source_entry) {
        return Number{0};
    }

    if (!std::holds_alternative<SetType>(source_entry->value)) {
        return Error{"WRONGTYPE Operation against a key holding the wrong kind of value"};
    }

    SetType& source_set = std::get<SetType>(source_entry->value);
    auto source_it = source_set.find(member);

    if (source_it == source_set.end()) {
        return Number{0};
    }

    if (source_key == destination_key) {
        return Number{1};
    }

    Entry* destination_entry = db.GetEntry(destination_key);
    bool destination_is_new = (destination_entry == nullptr);

    if (!destination_is_new && !std::holds_alternative<SetType>(destination_entry->value)) {
        return Error{"WRONGTYPE Operation against a key holding the wrong kind of value"};
    }

    size_t member_memory = sizeof(std::string) + member.size();

    if (destination_is_new) {
        size_t allocated_memory = db.GetNewKeyOverhead(destination_key) + sizeof(SetType);

        MemoryGuard guard(db);
        if (!guard.Allocate(allocated_memory)) {
            return Error{"OOM command not allowed when used memory > 'maxmemory'"};
        }

        SetType new_destination;
        new_destination.insert(member);

        destination_entry = db.Put(destination_key, std::move(new_destination));
        destination_entry->data_size = allocated_memory + member_memory;

        source_set.erase(source_it);
        source_entry->data_size -= member_memory;

        if (source_set.empty()) {
            db.Delete(source_key);
        }

        guard.Commit();

        return Number{1};
    }

    SetType& destination_set = std::get<SetType>(destination_entry->value);
    bool need_insert = !destination_set.contains(member);

    if (need_insert) {
        destination_set.insert(member);

        destination_entry->data_size += member_memory;

    } else {
        db.FreeMemory(member_memory);
    }

    source_set.erase(source_it);
    source_entry->data_size -= member_memory;

    if (source_set.empty()) {
        db.Delete(source_key);
    }

    return Number{1};
}

namespace {

    struct GeoSearchItem {
        std::string member;
        GeoPoint point;
        double distance;
    };

    Response ParseGeoSearchArguments(const std::vector<std::string>& args, size_t start_index,
                                     GeoPoint& center, double& radius_km,
                                     std::optional<bool>& asc, std::optional<size_t>& count) {
        if (args.size() < start_index + 6) {
            return Error{"ERR syntax error"};
        }

        if (ToUpperString(args[start_index]) != "FROMLONLAT" || ToUpperString(args[start_index + 3]) != "BYRADIUS") {
            return Error{"ERR syntax error"};
        }

        std::expected<double, ParseError> longitude = ToDouble(args[start_index + 1]);
        std::expected<double, ParseError> latitude = ToDouble(args[start_index + 2]);
        std::expected<double, ParseError> radius = ToDouble(args[start_index + 4]);

        if (!longitude.has_value()) {
            return DoubleParseErrorToResponse(longitude.error());
        }
        if (!latitude.has_value()) {
            return DoubleParseErrorToResponse(latitude.error());
        }
        if (!radius.has_value()) {
            return DoubleParseErrorToResponse(radius.error());
        }

        if (longitude.value() < -180.0 || longitude.value() > 180.0 ||
            latitude.value() < -85.05112878 || latitude.value() > 85.05112878) {
            return Error{"ERR invalid longitude,latitude pair"};
        }

        std::expected<double, ParseError> unit_to_km = UnitToKmMultiplier(args[start_index + 5]);
        if (!unit_to_km.has_value()) {
            return UnitParseErrorToResponse(unit_to_km.error());
        }

        if (radius.value() < 0) {
            return Error{"ERR radius must be positive"};
        }

        center = GeoPoint{longitude.value(), latitude.value()};
        radius_km = radius.value() * unit_to_km.value();

        size_t i = start_index + 6;
        while (i < args.size()) {
            std::string option = ToUpperString(args[i]);

            if (option == "ASC") {
                asc = true;
                ++i;
                
            } else if (option == "DESC") {
                asc = false;
                ++i;

            } else if (option == "COUNT") {
                if (i + 1 >= args.size()) {
                    return Error{"ERR syntax error"};
                }

                std::expected<long long, ParseError> parsed_count = ToNonNegativeLongLong(args[i + 1]);
                if (!parsed_count.has_value()) {
                    return IntegerParseErrorToResponse(parsed_count.error());
                }

                count = parsed_count.value();
                i += 2;

            } else {
                return Error{"ERR syntax error"};
            }
        }

        return SimpleString{"OK"};
    }

    std::vector<GeoSearchItem> FindGeoItems(const GeoPointType& geo, const GeoPoint& center,
                                            double radius_km, std::optional<bool> asc,
                                            std::optional<size_t> count) {
        std::vector<GeoSearchItem> result;

        for (const auto& [member, point] : geo) {
            double distance = HaversineDistanceKm(center, point);

            if (distance <= radius_km) {
                result.push_back(GeoSearchItem{member, point, distance});
            }
        }

        if (asc.has_value()) {
            std::sort(result.begin(), result.end(), [&](const GeoSearchItem& lhs, const GeoSearchItem& rhs) {
                if (asc.value()) {
                    return lhs.distance < rhs.distance;
                }
                return lhs.distance > rhs.distance;
            });
        }

        if (count.has_value() && result.size() > count.value()) {
            result.resize(count.value());
        }

        return result;
    }

    Array GeoSearchItemsToArray(const std::vector<GeoSearchItem>& items) {
        std::vector<ArrayHelper> result;
        result.reserve(items.size());

        for (const auto& item : items) {
            result.push_back(ArrayHelper{BulkString{item.member}});
        }

        return Array{result};
    }

}

Response ExecuteGeoadd(DataStorage& db, const std::vector<std::string>& args) {
    if (args.size() < 4 || (args.size() - 1) % 3 != 0) {
        return Error{"ERR wrong number of arguments for 'geoadd' command"};
    }

    const std::string& key = args[0];

    std::vector<std::pair<std::string, GeoPoint>> points;
    points.reserve((args.size() - 1) / 3);

    for (size_t i = 1; i < args.size(); i += 3) {
        std::expected<double, ParseError> longitude = ToDouble(args[i]);
        std::expected<double, ParseError> latitude = ToDouble(args[i + 1]);

        if (!longitude.has_value()) {
            return DoubleParseErrorToResponse(longitude.error());
        }
        if (!latitude.has_value()) {
            return DoubleParseErrorToResponse(latitude.error());
        }

        if (longitude.value() < -180.0 || longitude.value() > 180.0 ||
            latitude.value() < -85.05112878 || latitude.value() > 85.05112878) {
            return Error{"ERR invalid longitude,latitude pair"};
        }

        points.push_back({args[i + 2], GeoPoint{longitude.value(), latitude.value()}});
    }

    Entry* entry = db.GetEntry(key);
    bool is_new = (entry == nullptr);

    if (!is_new && !std::holds_alternative<GeoPointType>(entry->value)) {
        return Error{"WRONGTYPE Operation against a key holding the wrong kind of value"};
    }

    size_t total_memory = 0;
    size_t added_count = 0;

    if (is_new) {
        GeoPointType new_geo;

        for (const auto& [member, point] : points) {
            new_geo[member] = point;
        }

        total_memory += db.GetNewKeyOverhead(key) + DataStorage::EstimateValueMemory(new_geo);
        added_count = new_geo.size();

        MemoryGuard guard(db);
        if (!guard.Allocate(total_memory)) {
            return Error{"OOM command not allowed when used memory > 'maxmemory'"};
        }

        entry = db.Put(key, std::move(new_geo));
        entry->data_size = total_memory;
        guard.Commit();

        return Number{static_cast<long long>(added_count)};
    }

    GeoPointType& geo = std::get<GeoPointType>(entry->value);
    GeoPointType new_points;

    for (const auto& [member, point] : points) {
        if (!geo.contains(member)) {
            new_points[member] = point;
        }
    }

    for (const auto& [member, point] : new_points) {
        total_memory += EstimateGeoPointMemory(member);
        ++added_count;
    }

    MemoryGuard guard(db);
    if (!guard.Allocate(total_memory)) {
        return Error{"OOM command not allowed when used memory > 'maxmemory'"};
    }

    try {
        for (const auto& [member, point] : new_points) {
            geo[member] = point;
        }
    } catch (...) {
        for (const auto& [member, point] : new_points) {
            geo.erase(member);
        }
        throw;
    }

    for (const auto& [member, point] : points) {
        if (!new_points.contains(member)) {
            geo[member] = point;
        }
    }

    entry->data_size += total_memory;
    guard.Commit();

    return Number{static_cast<long long>(added_count)};
}

Response ExecuteGeopos(DataStorage& db, const std::vector<std::string>& args) {
    if (args.size() < 2) {
        return Error{"ERR wrong number of arguments for 'geopos' command"};
    }

    Entry* entry = db.GetEntry(args[0]);
    std::vector<ArrayHelper> result;
    result.reserve(args.size() - 1);

    if (!entry) {
        for (size_t i = 1; i < args.size(); ++i) {
            result.push_back(ArrayHelper{Nil{}});
        }
        return Array{result};
    }

    if (!std::holds_alternative<GeoPointType>(entry->value)) {
        return Error{"WRONGTYPE Operation against a key holding the wrong kind of value"};
    }

    const GeoPointType& geo = std::get<GeoPointType>(entry->value);

    for (size_t i = 1; i < args.size(); ++i) {
        auto it = geo.find(args[i]);

        if (it == geo.end()) {
            result.push_back(ArrayHelper{Nil{}});
            continue;
        }

        std::vector<ArrayHelper> position;
        position.push_back(ArrayHelper{BulkString{FormatDouble(it->second.longitude)}});
        position.push_back(ArrayHelper{BulkString{FormatDouble(it->second.latitude)}});

        result.push_back(ArrayHelper{Array{position}});
    }

    return Array{result};
}

Response ExecuteGeodist(DataStorage& db, const std::vector<std::string>& args) {
    if (args.size() < 3 || args.size() > 4) {
        return Error{"ERR wrong number of arguments for 'geodist' command"};
    }

    std::string unit = "m";
    if (args.size() == 4) {
        unit = args[3];
    }

    std::expected<double, ParseError> km_to_unit = KmToUnitMultiplier(unit);
    if (!km_to_unit.has_value()) {
        return UnitParseErrorToResponse(km_to_unit.error());
    }

    Entry* entry = db.GetEntry(args[0]);

    if (!entry) {
        return Nil{};
    }

    if (!std::holds_alternative<GeoPointType>(entry->value)) {
        return Error{"WRONGTYPE Operation against a key holding the wrong kind of value"};
    }

    const GeoPointType& geo = std::get<GeoPointType>(entry->value);
    auto first = geo.find(args[1]);
    auto second = geo.find(args[2]);

    if (first == geo.end() || second == geo.end()) {
        return Nil{};
    }

    double distance = HaversineDistanceKm(first->second, second->second) * km_to_unit.value();
    return BulkString{FormatDouble(distance)};
}

Response ExecuteGeosearch(DataStorage& db, const std::vector<std::string>& args) {
    if (args.size() < 7) {
        return Error{"ERR wrong number of arguments for 'geosearch' command"};
    }

    const std::string& key = args[0];
    GeoPoint center{};
    double radius_km = 0.0;
    std::optional<bool> asc;
    std::optional<size_t> count;

    Response parse_response = ParseGeoSearchArguments(args, 1, center, radius_km, asc, count);
    if (std::holds_alternative<Error>(parse_response)) {
        return parse_response;
    }

    Entry* entry = db.GetEntry(key);
    if (!entry) {
        return Array{};
    }

    if (!std::holds_alternative<GeoPointType>(entry->value)) {
        return Error{"WRONGTYPE Operation against a key holding the wrong kind of value"};
    }

    const GeoPointType& geo = std::get<GeoPointType>(entry->value);
    std::vector<GeoSearchItem> items = FindGeoItems(geo, center, radius_km, asc, count);

    return GeoSearchItemsToArray(items);
}

Response ExecuteGeosearchstore(DataStorage& db, const std::vector<std::string>& args) {
    if (args.size() < 8) {
        return Error{"ERR wrong number of arguments for 'geosearchstore' command"};
    }

    const std::string& destination_key = args[0];
    const std::string& source_key = args[1];

    GeoPoint center{};
    double radius_km = 0.0;
    std::optional<bool> asc;
    std::optional<size_t> count;

    Response parse_response = ParseGeoSearchArguments(args, 2, center, radius_km, asc, count);
    if (std::holds_alternative<Error>(parse_response)) {
        return parse_response;
    }

    Entry* source_entry = db.GetEntry(source_key);
    if (!source_entry) {
        db.Delete(destination_key);
        return Number{0};
    }

    if (!std::holds_alternative<GeoPointType>(source_entry->value)) {
        return Error{"WRONGTYPE Operation against a key holding the wrong kind of value"};
    }

    const GeoPointType& source_geo = std::get<GeoPointType>(source_entry->value);
    std::vector<GeoSearchItem> items = FindGeoItems(source_geo, center, radius_km, asc, count);

    if (items.empty()) {
        db.Delete(destination_key);
        return Number{0};
    }

    GeoPointType destination_geo;
    for (const auto& item : items) {
        destination_geo[item.member] = item.point;
    }

    size_t new_memory = DataStorage::EstimateValueMemory(destination_geo);
    Entry* old_entry = db.GetEntry(destination_key);

    MemoryGuard guard(db);

    if (old_entry) {
        size_t old_memory = DataStorage::EstimateValueMemory(old_entry->value);
        size_t old_data_size = old_entry->data_size;

        if (new_memory > old_memory) {
            if (!guard.Allocate(new_memory - old_memory)) {
                return Error{"OOM command not allowed when used memory > 'maxmemory'"};
            }
        }

        Entry* destination_entry = db.Put(destination_key, std::move(destination_geo));
        destination_entry->data_size = old_data_size - old_memory + new_memory;

        if (new_memory < old_memory) {
            db.FreeMemory(old_memory - new_memory);
        }
    } else {
        size_t needed = db.GetNewKeyOverhead(destination_key) + new_memory;

        if (!guard.Allocate(needed)) {
            return Error{"OOM command not allowed when used memory > 'maxmemory'"};
        }

        Entry* destination_entry = db.Put(destination_key, std::move(destination_geo));
        destination_entry->data_size = needed;
    }

    guard.Commit();

    return Number{static_cast<long long>(items.size())};
}

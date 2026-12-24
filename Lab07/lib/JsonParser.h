#pragma once
#include "InputManager.h"
#include <string>
#include <map>
#include <vector>
#include "RussianStringUtil.h"
#include <cstdint>
#include <limits>
#include <expected>


struct CarrierInfo {
    std::string title = "";
    std::string url = "";
    std::string phone = "";
    std::string email = "";
};

struct RouteSegment {
    std::string from = "";
    std::string to = "";
    std::string dep_time = "";
    std::string arr_time = "";
    std::string transport_type = "";
    CarrierInfo carrier;
    uint64_t duration_sec = 0;
};

struct Transfers {
    std::string transfer_city = "";
    int wait_minutes = 0;
};

struct Route {
    std::vector<RouteSegment> thread;
    std::vector<Transfers> transfers;
    
    uint8_t transfers_count = 0;
    uint64_t total_time_sec = 0;
    std::string departure_time = "";
    std::string arrival_time = "";
};




namespace json_parser {
    uint64_t IsoToSeconds(const std::string& iso);
    uint64_t GetTravelTime(const std::string& start, const std::string finish);

    std::expected<std::map<std::string, std::string>, std::string> ParseCities(const std::string& raw_stations_json);
    std::expected<std::vector<Route>, std::string> ParseComplexRoutes(const std::string& raw_json, const OptionalParameters& opt_params);
}



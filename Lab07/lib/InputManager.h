#pragma once
#include <string>
#include <cstdint>
#include <set>
#include <vector>


const size_t kMaxNumberOfTransfers = 255;

struct LexicoGraphicComparer {
    bool operator()(const std::string& lhs, const std::string& rhs) const;
};


struct RequiredParameters {
    std::string key_ = "";
    std::string from_ = "";
    std::string to_ = "";
    std::string date_ = "";
};


struct OptionalParameters {
    std::set<std::string, LexicoGraphicComparer> transport_types_;
    std::string min_departure_time_ = "00:00";
    uint8_t number_transfers_ = kMaxNumberOfTransfers;
    uint64_t max_travel_time = 0;

};

enum RoutesSortType {
    TIME_SORT,
    TRANSFERS_SORT,
    TRAVEL_TIME_SORT
};



class InputManager {
private:
    
    std::string key_ = "";

    std::set<std::string, LexicoGraphicComparer> GetTypes(const std::string& input_string, const std::string& delimiter) const; 
    std::string GetTrimedString(const std::string& str, const char* remove = " \n\t") const;
    std::string ValidateEmptyString(const char* parameter_name) const;

    std::string RequestParameter(const char* parameter_name) const;
    
    std::string GetKey() const;
    std::string GetStationFrom() const;
    std::string GetStationTo() const;
    std::string GetDate() const;
    
    std::string GetTime() const;
    std::set<std::string, LexicoGraphicComparer> GetTransportsTypes() const;
    uint8_t GetNumberOfTransfers() const;
    uint8_t GetCityNumber() const;
    uint64_t GetNumber(uint64_t min_value, uint64_t max_value) const;
    uint64_t GetMinTravelTime() const;

public:
    InputManager();
    RequiredParameters GetRequiredParameters() const;
    OptionalParameters GetOptionalParameters() const;
    std::string ResolveCityAmbiguity(const std::vector<std::string>& cities_names) const;
    RoutesSortType GetRoutesSortType() const;
    bool ShouldContinue(const std::string& message) const;
    bool SpecifyRouteDetails() const;
    uint64_t GetRouteNumber(size_t max_value) const;
}; 
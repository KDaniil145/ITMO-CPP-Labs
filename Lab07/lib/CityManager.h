#pragma once
#include <map>
#include <string>
#include <vector>
#include <limits>
#include <optional>



struct LevenshteinState {
    std::vector<std::string> cities_names = std::vector<std::string>(5, "");
    std::vector<size_t> dp = std::vector<size_t>(5, (std::numeric_limits<size_t>::max)());

    void InsertCity(const std::string& inserted_city, size_t dp_city);
};


class CityManager {
private:
    std::map<std::string, std::string> cities_codes_;

    std::map<std::string, std::string> GetCitiesCodesMap(const std::string& raw_json_cities) const;
    
public:
    CityManager() = default;
    CityManager(const std::string& raw_json);
    CityManager(const std::map<std::string, std::string>& cities_codes);

    bool IsEmpty() const;

    std::optional<std::string> GetCityCode(const std::string& name) const;

    std::vector<std::string> GetMostSimilarCities(const std::string& city_name) const;
};
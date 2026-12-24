#include "CityManager.h"
#include "RussianStringUtil.h"
#include "nlohmann/json.hpp"
#include <string>
#include <vector>
#include <map>
#include <cstddef>
#include <utility>


CityManager::CityManager(const std::string& raw_json) {
    cities_codes_ = GetCitiesCodesMap(raw_json);
}

CityManager::CityManager(const std::map<std::string, std::string>& cities_codes) 
: cities_codes_(cities_codes) {}


std::map<std::string, std::string> CityManager::GetCitiesCodesMap(const std::string& raw_cities_json) const {
    auto json = nlohmann::json::parse(raw_cities_json);
    return json.get<std::map<std::string, std::string>>();
}


bool CityManager::IsEmpty() const {
    return cities_codes_.empty();
}



std::optional<std::string> CityManager::GetCityCode(const std::string& search_city) const {

    if (cities_codes_.contains(search_city)) {
        return cities_codes_.at(search_city);
    }

    auto search_city_lower_case = russian_string_util::ToLowerRussian(search_city);

    for (const auto& [city, code] : cities_codes_) {
        if (russian_string_util::ToLowerRussian(city) == search_city_lower_case) {
            return code;
        }
    }

    return std::nullopt;
}


std::vector<std::string> CityManager::GetMostSimilarCities(const std::string& search_city) const {
    LevenshteinState possible_cities;

    for (const auto& [city, code] : cities_codes_) {
        size_t diff = russian_string_util::GetLevenshtainDistance(search_city, city);
        possible_cities.InsertCity(city, diff);
    }

    return possible_cities.cities_names;
}


void LevenshteinState::InsertCity(const std::string& inserted_city, size_t dp_city) {
        int size = dp.size();

        if (dp_city >= dp[size - 1]) {
            return ;
        }

        dp[size - 1] = dp_city;
        cities_names[size - 1] = inserted_city;


        for (int i = size - 1; i > 0; --i) {

            if (dp[i] < dp[i - 1]) {
                std::swap(cities_names[i], cities_names[i - 1]);
                std::swap(dp[i], dp[i - 1]);
            } else {
                break;
            }

        }
    }
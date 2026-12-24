#include "TravelApp.h"
#include "TTaskScheduler.h"

#include <cstdlib>
#include <iostream>
#include <string>
#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <cpr/cpr.h>
#include <nlohmann/json.hpp>




std::string TravelApp::GetKey(const std::string& key_name) const {
    const char* env_key = std::getenv(key_name.c_str());

    if (env_key != nullptr) {
        return std::string(env_key);
    }

    std::cout << "\nВ переменных среды нет ключа с названием \"" << key_name << "\". Введите ключ вручную:\n";

    std::string key;
    std::getline(std::cin, key);

    return key;
}


double TravelApp::CalculateDistanceKm(double first_latitude, double first_longitude,
                                      double second_latitude, double second_longitude) const {
    const double pi = 3.14159265358979323846;
    const double earth_radius_km = 6371.0;

    double first_latitude_rad = first_latitude * pi / 180.0;
    double second_latitude_rad = second_latitude * pi / 180.0;

    double delta_latitude = (second_latitude - first_latitude) * pi / 180.0;
    double delta_longitude = (second_longitude - first_longitude) * pi / 180.0;

    double value =
        std::sin(delta_latitude / 2.0) * std::sin(delta_latitude / 2.0) +
        std::cos(first_latitude_rad) *
        std::cos(second_latitude_rad) *
        std::sin(delta_longitude / 2.0) *
        std::sin(delta_longitude / 2.0);

    double angle = 2.0 * std::atan2(std::sqrt(value), std::sqrt(1.0 - value));

    return earth_radius_km * angle;
}


Location TravelApp::GetLocation() const {
    std::string key = GetKey("TWO_IP_KEY");

    cpr::Response response = cpr::Get(
        cpr::Url{"https://api.2ip.io"},
        cpr::Parameters{
            {"token", key}
        },
        cpr::Timeout{100000}
    );

    if (response.error.code != cpr::ErrorCode::OK) {
        throw std::runtime_error(
            "2IP запрос неудачен. Ошибка: " + response.error.message
        );
    }
    
    if (response.status_code != 200) {
        throw std::runtime_error(
            "2IP запрос неудачен. Код ошибки: " + std::to_string(response.status_code) +
            "\nИнформация об ошибке: " + response.text
        );
    }

    nlohmann::json data = nlohmann::json::parse(response.text);

    Location location;

    if (data["lat"].is_string()) {
        location.latitude = std::stod(data["lat"].get<std::string>());
    } else {
        location.latitude = data["lat"].get<double>();
    }

    if (data["lon"].is_string()) {
        location.longitude = std::stod(data["lon"].get<std::string>());
    } else {
        location.longitude = data["lon"].get<double>();
    }

    location.city = data.value("city", "Неизвестный город");
    location.country = data.value("country", "Неизвестная страна");
     
    return location;
}

Weather TravelApp::GetWeather(const Location& location) const {
    cpr::Response response = cpr::Get(
        cpr::Url{"https://api.open-meteo.com/v1/forecast"},
        cpr::Parameters{
            {"latitude", std::to_string(location.latitude)},
            {"longitude", std::to_string(location.longitude)},
            {"current", "temperature_2m,precipitation,weather_code,wind_speed_10m"},
            {"temperature_unit", "celsius"},
            {"wind_speed_unit", "kmh"},
            {"precipitation_unit", "mm"},
            {"timezone", "auto"}
        },
        cpr::Timeout{100000}
    );

    if (response.error.code != cpr::ErrorCode::OK) {
        throw std::runtime_error(
            "Open-Meteo запрос неудачен. Ошибка: " + response.error.message
        );
    }

    if (response.status_code != 200) {
        throw std::runtime_error(
            "Open-Meteo запрос неудачен. Код ошибки: " + std::to_string(response.status_code) +
            "\nИнформация об ошибке: " + response.text
        );
    }

    nlohmann::json data = nlohmann::json::parse(response.text);
    const auto& current = data["current"];

    Weather weather;
    weather.temperature = current.value("temperature_2m", 0.0);
    weather.precipitation = current.value("precipitation", 0.0);
    weather.weather_code = current.value("weather_code", 0);
    weather.wind_speed = current.value("wind_speed_10m", 0.0);

    return weather;
}


bool TravelApp::StartsWith(const std::string& text, const std::string& prefix) const {
    return text.size() >= prefix.size() && text.substr(0, prefix.size()) == prefix;
}

std::vector<Place> TravelApp::GetPlaces(const Location& location) const {
    std::string key = GetKey("GEOAPIFY_API_KEY");

    std::string filter = "circle:" +
        std::to_string(location.longitude) + "," +
        std::to_string(location.latitude) + ",3000";

    cpr::Response response = cpr::Get(
        cpr::Url{"https://api.geoapify.com/v2/places"},
        cpr::Parameters{
            {"categories", "tourism.attraction,tourism.sights,entertainment.museum,catering.restaurant,catering.cafe,leisure.park"},
            {"filter", filter},
            {"limit", "20"},
            {"apiKey", key}
        },
        cpr::Timeout{100000}
    );

    if (response.error.code != cpr::ErrorCode::OK) {
        throw std::runtime_error(
            "Geoapify запрос неудачен. Ошибка: " + response.error.message
        );
    }

    if (response.status_code != 200) {
        throw std::runtime_error(
            "Geoapify запрос неудачен. Код ошибки: " + std::to_string(response.status_code) +
            "\nИнформация об ошибке: " + response.text
        );
    }

    nlohmann::json data = nlohmann::json::parse(response.text);

    std::vector<Place> places;

    if (!data.contains("features")) {
        return places;
    }

    for (const auto& feature : data["features"]) {
        const auto& properties = feature["properties"];

        Place place;

        if (!properties.contains("name") || !properties["name"].is_string()) {
            continue;
        }

        place.name = properties["name"].get<std::string>();
        place.category = "other";

        if (feature.contains("geometry")) {
            const auto& coordinates = feature["geometry"]["coordinates"];
            place.longitude = coordinates[0].get<double>();
            place.latitude = coordinates[1].get<double>();
        }

        place.distance_km = CalculateDistanceKm(location.latitude, location.longitude, place.latitude, place.longitude);

        if (properties.contains("categories")) {
            const auto& categories = properties["categories"];

            for (const auto& category : categories) {
                std::string value = category.get<std::string>();

                if (value == "entertainment.museum" || StartsWith(value, "entertainment.museum.")) {
                    place.category = "Музей";
                    break;

                } else if (value == "catering.restaurant" || StartsWith(value, "catering.restaurant.")) {
                    place.category = "Ресторан";
                    break;

                } else if (value == "catering.cafe" || StartsWith(value, "catering.cafe.")) {
                    place.category = "Кафе";
                    break;

                } else if (value == "leisure.park" || StartsWith(value, "leisure.park.")) {
                    place.category = "Парк";
                    break;

                } else if (value == "tourism.attraction" || StartsWith(value, "tourism.attraction.") ||
                           value == "tourism.sights" || StartsWith(value, "tourism.sights.")) {
                    place.category = "Достопримечательность";
                    break;
                }
            }
        }
        places.push_back(place);
        
    }

    return places;
}


std::vector<Place> TravelApp::Recommend(const Weather& weather, std::vector<Place> places) const {
    bool bad_weather = weather.precipitation > 0.0 || weather.wind_speed >= 30.0 || weather.weather_code >= 51;

    std::vector<Place> result;

    for (const Place& place : places) {
        if (result.size() >= 10) { 
            break;
        }

        if (bad_weather) {
            if (place.category == "Музей" ||
                place.category == "Ресторан" ||
                place.category == "Кафе") {
                result.push_back(place);
            }
        } else {
            if (place.category == "Парк" ||
                place.category == "Достопримечательность" ||
                place.category == "Музей" ||
                place.category == "Ресторан" ||
                place.category == "Кафе") {
                result.push_back(place);
            }
        }
    }

    std::sort(
        result.begin(),
        result.end(),
        [](const Place& left, const Place& right) {
            return left.distance_km < right.distance_km;
        }
    );

    return result;
}


void TravelApp::Print( const Location& location, const Weather& weather, const std::vector<Place>& places) const {
    std::cout << "Местоположение:\n";
    std::cout << "  Город: " << location.city << '\n';
    std::cout << "  Страна: " << location.country << '\n';
    std::cout << "  Широта: " << location.latitude << '\n';
    std::cout << "  Долгота: " << location.longitude << "\n\n";

    std::cout << "Погода:\n";
    std::cout << "  Температура: " << weather.temperature << " °C\n";
    std::cout << "  Осадки: " << weather.precipitation << " мм\n";
    std::cout << "  Скорость ветра: " << weather.wind_speed << " км/ч\n";

    bool bad_weather = weather.precipitation > 0.0 || weather.wind_speed >= 30.0 || weather.weather_code >= 51;

    if (bad_weather) {
        std::cout << "Погода не очень подходит для долгих прогулок на улице\n";
        std::cout << "Лучше выбрать места в помещении:\n";
    } else {
        std::cout << "Погода подходит для прогулки\n";
        std::cout << "Рекомендованные места:\n";
    }

    if (places.empty()) {
        std::cout << "Подходящих мест не найдено.\n";
        return;
    }

    for (std::size_t i = 0; i < places.size(); ++i) {
        std::cout << i + 1 << ". " << places[i].category << " \""
                  << places[i].name << "\"" 
                  << " - " << places[i].distance_km << " км\n";;
    }
}


void TravelApp::Run() const {
    TTaskScheduler scheduler;

    auto location_task = scheduler.add(&TravelApp::GetLocation, this);
    auto weather_task = scheduler.add(&TravelApp::GetWeather, this, location_task.getFutureResult<const Location&>());
    auto places_task = scheduler.add(&TravelApp::GetPlaces, this, location_task.getFutureResult<const Location&>());
    auto recommendations_task = scheduler.add(&TravelApp::Recommend, this, 
        weather_task.getFutureResult<const Weather&>(), places_task.getFutureResult<std::vector<Place>>());

        
    scheduler.executeAll();

    const Location& location = location_task.getResultSync<const Location&>();
    const Weather& weather = weather_task.getResultSync<const Weather&>();
    const std::vector<Place>& recommendations = recommendations_task.getResultSync<const std::vector<Place>&>();

    Print(location, weather, recommendations);
}

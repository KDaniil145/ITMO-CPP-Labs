#pragma once

#include <string>
#include <vector>


struct Location {
    double latitude = 0.0;
    double longitude = 0.0;
    std::string city;
    std::string country;
};

struct Weather {
    double temperature = 0.0;
    double precipitation = 0.0;
    int weather_code = 0;
    double wind_speed = 0.0;
};

struct Place {
    std::string name;
    std::string category;

    double latitude = 0.0;
    double longitude = 0.0;
    double distance_km = 0.0;
};


class TravelApp {
private:
    bool StartsWith(const std::string& text, const std::string& prefix) const;
    double CalculateDistanceKm(double first_latitude, double first_longitude,
                                            double second_latitude, double second_longitude) const;

    std::string GetKey(const std::string& key_name) const;
    Location GetLocation() const;
    Weather GetWeather(const Location& location) const;
    std::vector<Place> GetPlaces(const Location& location) const;
    std::vector<Place> Recommend(const Weather& weather, std::vector<Place> places) const;
    void Print(const Location& location, const Weather& weather, const std::vector<Place>& places) const;

public:
    void Run() const;
};
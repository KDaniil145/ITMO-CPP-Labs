#include "JsonParser.h"
#include "RussianStringUtil.h"
#include "InputManager.h"
#include <string>
#include <map>
#include <nlohmann/json.hpp>
#include <iostream>
#include <cstdint>
#include <ctime>
#include <sstream>
#include <iomanip>
#include <vector>
#include <cstddef>
#include <expected>



namespace json_parser {

    uint64_t IsoToSeconds(const std::string& iso_string) {
        if (iso_string.empty() || iso_string.length() < 16) { return 0; }

        std::tm time_data = {};
        std::istringstream input_stream{iso_string};

        if (!(input_stream >> std::get_time(&time_data, "%Y-%m-%dT%H:%M:%S"))) {
            input_stream.clear();
            input_stream.str(iso_string);
            if (!(input_stream >> std::get_time(&time_data, "%Y-%m-%dT%H:%M"))) { return 0; }
        }

        std::time_t unix_time = std::mktime(&time_data);
        if (unix_time == -1) { return 0; }

        std::string timezone_offset;
        input_stream >> timezone_offset;

        if (timezone_offset.length() >= 3 && (timezone_offset[0] == '+' || timezone_offset[0] == '-')) {
            int offset_sign = (timezone_offset[0] == '+') ? 1 : -1;
            
            int offset_hours = std::stoi(timezone_offset.substr(1, 2));
            int offset_minutes = 0;
            
            if (timezone_offset.length() >= 6) {
                offset_minutes = std::stoi(timezone_offset.substr(4, 2));
            }

            unix_time -= (offset_hours * 3600 + offset_minutes * 60) * offset_sign;
        }

        return static_cast<uint64_t>(unix_time);
    }


    uint64_t GetTravelTime(const std::string& start, const std::string finish) {
        return IsoToSeconds(finish) - IsoToSeconds(start);
    }


    std::expected<std::map<std::string, std::string>, std::string> ParseCities(const std::string& raw_json) {
        nlohmann::json json;
        
        try {
            json = nlohmann::json::parse(raw_json);

        } catch (const nlohmann::json::exception& e) {

            return std::unexpected("Ошибка парсинга json станций: " + std::string(e.what()));
        }


        std::map<std::string, std::string> cities_map;
        
        try {
            for (const auto& country : json.at("countries")) {
                for (const auto& region : country.value("regions", nlohmann::json::array())) {
                    for (const auto& settlement : region.value("settlements", nlohmann::json::array())) {

                        try {
                            std::string city_name = settlement.at("title");
                            std::string city_code = settlement.at("codes").at("yandex_code");

                            cities_map[city_name] = city_code;

                         } catch (const nlohmann::json::exception&) {
                            continue;
                         }
                    }
                }
            }
        } catch (const nlohmann::json::exception& e) {
            return std::unexpected("Ошибка в формате данных json станций: " + std::string(e.what()));
        }

        return cities_map;
    }



    std::expected<std::vector<Route>, std::string> ParseComplexRoutes(const std::string& raw_json, const OptionalParameters& opt_params) {
        nlohmann::json json;
        
        try {
            json = nlohmann::json::parse(raw_json);

        } catch (const nlohmann::json::exception& e) {

            return std::unexpected("Ошибка парсинга json маршрутов: " + std::string(e.what()));
        }


        std::vector<Route> result;

        auto GetSafe = [](const nlohmann::json& j, const std::string& key) {
            return (j.contains(key) && !j[key].is_null()) ? j[key].get<std::string>() : "Не указан";
        };


        try {

            for (const auto& segment : json.value("segments", nlohmann::json::array())) {

                try {
                    Route route;
                    route.departure_time = segment.value("departure", "Не указано");
                    route.arrival_time = segment.value("arrival", "Не указано");


                    if (segment.contains("details") && segment["details"].is_array()) {
                        auto details = segment["details"];
                        route.transfers_count = details.size() - 1;


                        for (size_t i = 0; i < details.size(); ++i) {
                            const auto& threads_json = details[i];

                            if (threads_json.value("is_transfer", false)) { continue; }

                            if (!threads_json.contains("thread") || threads_json["thread"].is_null()) { continue; }


                            RouteSegment segment;

                            segment.from = GetSafe(threads_json.value("from", nlohmann::json::object()), "title");
                            segment.to   = GetSafe(threads_json.value("to", nlohmann::json::object()), "title");


                            segment.dep_time = threads_json.value("departure", "Не указано");
                            segment.arr_time = threads_json.value("arrival", "Не указано");
                            segment.duration_sec = threads_json.value("duration", 0ULL);


                            if (threads_json.contains("thread") && !threads_json["thread"].is_null()) {
                                const auto& inner_thread = threads_json["thread"];
                                
                                segment.transport_type = inner_thread.value("transport_type", "unknown");

                                if (inner_thread.contains("carrier") && !inner_thread["carrier"].is_null()) {
                                    const auto& carrier_json = inner_thread["carrier"];

                                    segment.carrier.title = GetSafe(carrier_json, "title");
                                    segment.carrier.phone = GetSafe(carrier_json, "phone");
                                    segment.carrier.url   = GetSafe(carrier_json, "url");
                                    segment.carrier.email = GetSafe(carrier_json, "email");
                                } else {
                                    segment.carrier.title = "Перевозчик не указан";
                                }
                            } else {
                                segment.transport_type = "unknown";
                                segment.carrier.title = "Данные отсутствуют";
                            }

                            route.thread.push_back(segment);

                            if (route.thread.size() > 1) {
                                Transfers transfer;
                                
                                const auto& prev = route.thread[route.thread.size() - 2];
                                
                                transfer.transfer_city = prev.to;

                                if (prev.arr_time != "Не указано" && segment.dep_time != "Не указано") {
                                    uint64_t wait_sec = GetTravelTime(prev.arr_time, segment.dep_time);
                                    transfer.wait_minutes = static_cast<int>(wait_sec / 60);
                                } else {
                                    transfer.wait_minutes = 0;
                                }

                                route.transfers.push_back(transfer);
                            }

                        }

                        if (!route.thread.empty()) {
                            std::string first_dep = route.thread.front().dep_time;
                            std::string last_arr = route.thread.back().arr_time;

                            if (first_dep != "Не указано" && last_arr != "Не указано") {
                                uint64_t total_time = GetTravelTime(first_dep, last_arr);

                                if (opt_params.max_travel_time > 0 && total_time > opt_params.max_travel_time * 60) { continue; } 
                                
                                route.total_time_sec = total_time;
                            }

                            route.transfers_count = static_cast<uint8_t>(route.thread.size() - 1);

                            if (route.transfers_count > opt_params.number_transfers_) { continue; }
                            
                            size_t t_pos = first_dep.find('T');
                            if (t_pos != std::string::npos && t_pos + 6 <= first_dep.length()) {
                                std::string route_time_hm = first_dep.substr(t_pos + 1, 5);
                                
                                if (route_time_hm < opt_params.min_departure_time_) {
                                    continue;
                                }
                            }

                        } else {
                            route.transfers_count = 0;
                        }


                    } else {
                        route.transfers_count = 0;
                        if (route.departure_time != "Не указано" && route.arrival_time != "Не указано") {
                            uint64_t total_time = GetTravelTime(route.departure_time, route.arrival_time);

                            if (opt_params.max_travel_time > 0 && total_time > opt_params.max_travel_time * 60) { continue; } 

                            size_t t_pos = route.departure_time.find('T');
                            if (t_pos != std::string::npos && t_pos + 6 <= route.departure_time.length()) {
                                std::string route_time_hm = route.departure_time.substr(t_pos + 1, 5);
                                
                                if (route_time_hm < opt_params.min_departure_time_) {
                                    continue;
                                }
                            }
                            
                            route.total_time_sec = total_time;
                        }

                        RouteSegment thread;

                        thread.from = GetSafe(segment.value("from", nlohmann::json::object()), "title");
                        thread.to   = GetSafe(segment.value("to", nlohmann::json::object()), "title");

                        thread.dep_time = route.departure_time;
                        thread.arr_time = route.arrival_time;


                        if (segment.contains("thread") && !segment["thread"].is_null()) {
                            const auto& thread_json = segment["thread"];
                            thread.transport_type = thread_json.value("transport_type", "unknown");

                            if (thread_json.contains("carrier") && !thread_json["carrier"].is_null()) {
                                const auto& carrier = thread_json["carrier"];
                                
                                thread.carrier.title = GetSafe(carrier, "title");
                                thread.carrier.phone = GetSafe(carrier, "phone");
                                thread.carrier.url   = GetSafe(carrier, "url");
                                thread.carrier.email = GetSafe(carrier, "email");
                            } else {
                                thread.carrier.title = "Не указан";
                            }
                        } else {
                            thread.transport_type = "unknown";
                        }

                        route.thread.push_back(thread);
                    }

                    if (!opt_params.transport_types_.empty()) {
                        bool valid = true;
                        for (const auto& thread : route.thread) {
                            if (opt_params.transport_types_.find(thread.transport_type) == opt_params.transport_types_.end()) {
                                valid = false;
                                break;
                            }
                        }
                        if (!valid) { continue; }
                    }

                    result.push_back(route);
                } catch (const nlohmann::json::exception& e) {
                    std::cerr << "Ошибка в сегменте маршрута. Он был пропещен\n";
                    continue;
                }
            } 
        } catch (const nlohmann::json::exception& e) {
            return std::unexpected("Ошибка в формате данных json маршрутов: " + std::string(e.what()));
        }
        return result;
    }

} // namespace json_parser
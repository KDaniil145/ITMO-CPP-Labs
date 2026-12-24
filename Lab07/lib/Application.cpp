#include "Application.h"
#include "RussianStringUtil.h"
#include <algorithm>
#include <iostream>
#include <nlohmann/json.hpp>
#ifdef _WIN32
#include <windows.h>
#endif


Application::Application() {
    auto cache_res = storage_.GetCitiesCache();

    if (cache_res) {
        city_manager_ = CityManager(*cache_res);
    } else {
        city_manager_ = CityManager("{}");
    }
}


CityLookupResult Application::GetValidatedCityCode(const std::string& city_name, ApiClient& api) {

    if (city_manager_.IsEmpty()) {
        auto res = api.GetRawResponse("stations_list");
        
        if (res.status_code != 200) {
            return {"", CityLookupResult::API_ERROR, static_cast<int>(res.status_code)};
        }

        auto parse_res = json_parser::ParseCities(res.text);
        if (!parse_res) {
            return {"", CityLookupResult::PARSE_ERROR, 0, parse_res.error()};
        }

        auto save_res = storage_.SaveRawData("cities.json", nlohmann::json(*parse_res).dump(4));
        if (!save_res) {
            return {"", CityLookupResult::PARSE_ERROR, 0, save_res.error()};
        }

        city_manager_ = CityManager(*parse_res);
    }


    auto code_optional = city_manager_.GetCityCode(city_name);
    if (code_optional) {
        return {*code_optional, CityLookupResult::SUCCESS};
    }


    auto similar = city_manager_.GetMostSimilarCities(city_name);

    if (!similar.empty()) {
        std::string resolved = input_.ResolveCityAmbiguity(similar);

        if (!resolved.empty()) {
            return {*city_manager_.GetCityCode(resolved), CityLookupResult::SUCCESS};
        }
        return {"", CityLookupResult::USER_CANCELLED};
    }

    return {"", CityLookupResult::NOT_FOUND};
}


bool Application::HandleCityLookupError(const CityLookupResult& res, const std::string& city_name, const ApiClient& api) const {
    std::string err_msg;
    
    switch (res.status) {
        case CityLookupResult::API_ERROR:
            err_msg = api.GetApiErrorMessage(res.api_status_code);
            break;
        case CityLookupResult::USER_CANCELLED:
            err_msg = "Выбор города отменен пользователем";
            break;
        case CityLookupResult::NOT_FOUND:
            err_msg = "Город '" + city_name + "' не найден. Проверьте правильность написания";
            break;
        case CityLookupResult::PARSE_ERROR:
            err_msg = "Ошибка данных: " + res.detail;
            break;
        default:
            break;
    }
    
    return input_.ShouldContinue(err_msg);
}


bool Application::ProcessRoute(const RequiredParameters& params, const CityLookupResult& from_res, 
                               const CityLookupResult& to_res, ApiClient& api) const {

    storage_.CleanOldRequestsCache();
    
    std::string route_request;
    std::string request_file_name = StorageManager::GetRequestKey(from_res.code, to_res.code, params.date_);
    

    auto cached = storage_.LoadRawData("requests/" + request_file_name);

    if (cached) {
        route_request = *cached;

    } else {
        auto search_res = api.GetRawResponse("search", {
            {"from", from_res.code}, 
            {"to", to_res.code}, 
            {"date", params.date_},
            {"transfers", "true"}
        });
        

        if (search_res.status_code != 200) {
            std::string err_msg = api.GetApiErrorMessage(search_res.status_code);
            return input_.ShouldContinue(err_msg);
        }

        route_request = search_res.text;
        auto save_res = storage_.SaveRawData("requests/" + request_file_name, route_request);

        if (!save_res) {
            return input_.ShouldContinue("Ошибка сохранения запроса: " + save_res.error());
        }
    }
    

    auto optional = input_.GetOptionalParameters();
    auto routes_res = json_parser::ParseComplexRoutes(route_request, optional);
    
    if (!routes_res) {
        return input_.ShouldContinue("Ошибка обработки маршрутов: " + routes_res.error());
    }

    auto routes = *routes_res;

    if (!routes.empty()) {
        SortRoutes(routes);

        output_manager::DisplayShortList(routes, 0, routes.size());
        

        bool refine_details = true;
        while (refine_details) {
            refine_details = input_.SpecifyRouteDetails();

            if (refine_details) {
                size_t index = input_.GetRouteNumber(routes.size());
                output_manager::DisplayFullRoute(routes[index]);
            }
        }
        return input_.ShouldContinue("");

    } else {
        return input_.ShouldContinue("Маршруты не найдены");
    }
}

void Application::SortRoutes(std::vector<Route>& routes) const {
    RoutesSortType sort_type = input_.GetRoutesSortType();
    
    std::sort(routes.begin(), routes.end(), 
              [sort_type](const Route& first, const Route& second) {

        switch (sort_type) {
            case TIME_SORT:
                if (first.departure_time != second.departure_time) { 
                    return first.departure_time < second.departure_time;
                }
                break;
            case TRANSFERS_SORT:
                if (first.transfers_count != second.transfers_count) { 
                    return first.transfers_count < second.transfers_count;
                }
                break;
            case TRAVEL_TIME_SORT:
                if (first.total_time_sec != second.total_time_sec) { 
                    return first.total_time_sec < second.total_time_sec;
                }
                break;
        }
        return std::tie(first.transfers_count, first.total_time_sec, first.departure_time) <
               std::tie(second.transfers_count, second.total_time_sec, second.departure_time);
    });
    
}

int Application::Run() {
    #ifdef _WIN32
        SetConsoleOutputCP(CP_UTF8);
        SetConsoleCP(CP_UTF8);
    #endif

    while (true) {
        auto required_params = input_.GetRequiredParameters();
        ApiClient api(required_params.key_);
        
        auto from_res = GetValidatedCityCode(required_params.from_, api);
        if (from_res.status != CityLookupResult::SUCCESS) {
            if (!HandleCityLookupError(from_res, required_params.from_, api)) {
                break;
            }
            continue;
        }
        
        auto to_res = GetValidatedCityCode(required_params.to_, api);
        if (to_res.status != CityLookupResult::SUCCESS) {
            if (!HandleCityLookupError(to_res, required_params.to_, api)) {
                break;
            }
            continue;
        }
        
        if (!ProcessRoute(required_params, from_res, to_res, api)) {
            break;
        }
    }
    
    return 0;
}
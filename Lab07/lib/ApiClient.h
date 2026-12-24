#pragma once
#include <string>
#include <cpr/cpr.h>
#include <nlohmann/json.hpp>
#include <map>
#include <string>
#include <vector>





struct CityLookupResult {
    std::string code = "";
    enum CityLookupStatus {
        SUCCESS,
        NOT_FOUND,
        API_ERROR,
        USER_CANCELLED,
        PARSE_ERROR
    } status;
    int api_status_code = 200;
    std::string detail = "";
};


class ApiClient {
private:
    std::string key_ = "";

public:
    ApiClient(const std::string& key);
    
    cpr::Response GetRawResponse(const std::string& endpoint, const std::map<std::string, std::string>& additional_parameters = {}) const;
    std::string GetApiErrorMessage(int code) const;
};
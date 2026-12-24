#pragma once
#include "InputManager.h"
#include "ApiClient.h"
#include "StorageManager.h"
#include "CityManager.h"
#include "JsonParser.h"
#include "OutputManager.h"
#include <string>
#include <vector>




class Application {
private:
    InputManager input_;
    StorageManager storage_;
    CityManager city_manager_;
    
    CityLookupResult GetValidatedCityCode(const std::string& city_name, ApiClient& api);
    
    bool ProcessRoute(const RequiredParameters& params, const CityLookupResult& from_res, 
                      const CityLookupResult& to_res, ApiClient& api) const;
    
    bool HandleCityLookupError(const CityLookupResult& res, const std::string& city_name, const ApiClient& api) const;
    
    void SortRoutes(std::vector<Route>& routes) const;

public:
    Application();
    int Run();

};
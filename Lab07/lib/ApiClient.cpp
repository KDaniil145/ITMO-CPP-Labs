#include "ApiClient.h"

#include <cpr/cpr.h>
#include <nlohmann/json.hpp>
#include <cstdlib>
#include <iostream>
#include <map>
#include <string>


ApiClient::ApiClient(const std::string& key) : key_(key) {}


cpr::Response ApiClient::GetRawResponse(const std::string& endpoint, const std::map<std::string, std::string>& additional_parameters) const {
    cpr::Parameters parameters = {{"apikey", key_}, {"format", "json"}};

    for (const auto& [key, value] : additional_parameters) {
        parameters.Add({key, value});
    }

    return cpr::Get(cpr::Url{"https://api.rasp.yandex-net.ru/v3.0/" + endpoint}, parameters);
}


std::string ApiClient::GetApiErrorMessage(int code) const {
    if (code == 0) {
        return "Нет соединения с интернетом или сервер недоступен";
    } else if (code == 401 || code == 403) {
        return "Ошибка авторизации (403): Проверьте ваш Яндекс API ключ";
    } else if (code == 404) {
        return "Ошибка 404: Ресурс не найден (возможно, изменился формат API)";
    } else {
        return "Неизвестная ошибка API. Код ответа: " + std::to_string(code);
    }
}
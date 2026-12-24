#include "InputManager.h"
#include <cctype>
#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <string>
#include <set>
#include <vector>



InputManager::InputManager() {
    key_ = GetKey();
}


bool LexicoGraphicComparer::operator()(const std::string& lhs, const std::string& rhs) const {
    auto lhs_first = lhs.begin();
    auto lhs_end = lhs.end();
    auto rhs_first = rhs.begin();
    auto rhs_end = rhs.end();


    while (lhs_first != lhs_end && rhs_first != rhs_end) {
        auto left = std::tolower(static_cast<unsigned char>(*lhs_first));
        auto right = std::tolower(static_cast<unsigned char>(*rhs_first));

        if (left < right) {
            return true;
        }
        if (left > right) {
            return false;
        }

        ++lhs_first;
        ++rhs_first;
    }


    if ((lhs_first == lhs_end) && (rhs_first != rhs_end)) {
        return true; 
    }

    return false;
}


std::set<std::string, LexicoGraphicComparer> InputManager::GetTypes(const std::string& input_string, const std::string& delimiter) const {

    std::set<std::string, LexicoGraphicComparer> transport_types;

    size_t start = 0;
    size_t end = input_string.find_first_of(delimiter, start);

    while (end != std::string::npos) {
        if (start != end) {
            transport_types.insert(GetTrimedString(input_string.substr(start, end - start)));
        }

        start = end + 1;
        end = input_string.find_first_of(delimiter, start);
    }


    if (start < input_string.length()) {
        transport_types.insert(GetTrimedString(input_string.substr(start)));
    }

    return transport_types;
}

std::string InputManager::GetTrimedString(const std::string& str, const char* remove) const {
    auto start_pos = str.find_first_not_of(remove);

    if (start_pos == std::string::npos) {
        return "";
    }
    
    auto end_pos = str.find_last_not_of(remove);

    return str.substr(start_pos, end_pos - start_pos + 1);
}


std::string InputManager::ValidateEmptyString(const char* parameter_name) const {
    std::string result_string = "";

    while (result_string.empty()) {
        std::cout << "Вы не ввели " << parameter_name << ", попробуйте снова: \n";
        std::getline(std::cin, result_string);
        result_string = GetTrimedString(result_string);
    }

    return result_string;
}


std::string InputManager::RequestParameter(const char* parameter_name) const {
    std::string parameter = "";
    std::getline(std::cin, parameter);
    parameter = GetTrimedString(parameter);

    if (parameter.empty()) {
        parameter = ValidateEmptyString(parameter_name);
    }

    return parameter;
}


std::string InputManager::GetKey() const {
    const char* env_key = std::getenv("YANDEX_API_KEY");
    std::string key = "";

    if (!env_key) {
        std::cout << "\nВ перемнных среды нет ключа с названием \"YANDEX_API_KEY\". Введите ключ вруную: \n";

        std::getline(std::cin, key);
        key = GetTrimedString(key);

    } else {
        return std::string(env_key);
    }


    if (key.empty()) {
        key = ValidateEmptyString("ключ");
    }

    return key;
}


std::string InputManager::GetStationFrom() const {
    std::cout << "\nВыберите начальный пункт вашего маршрута: \n";

    return RequestParameter("пункт старта");
}

std::string InputManager::GetStationTo() const {
    std::cout << "\nВыберите конечный пункт вашего маршрута: \n";

    return RequestParameter("конечный пункт");
}


std::string InputManager::GetDate() const {
    std::cout << "\nВведите дату отправления в формате YYYY-MM-DD: \n";

    return RequestParameter("дату отправления");
}

std::string InputManager::GetTime() const {
    std::cout << "\nВведите время отправления в формате HH:MM \n";

    return RequestParameter("время отправления");
}

std::set<std::string, LexicoGraphicComparer> InputManager::GetTransportsTypes() const {
    std::cout << "\nВведите через запятую допустимые виды транспорта: \n";

    std::string transport_types = RequestParameter("виды транспорта");
    return GetTypes(transport_types, "\n\t,;");
}

uint8_t InputManager::GetNumberOfTransfers() const {
    std::cout << "\nВведите допустимое количество пересадок (в диапазоне 0 - 255): \n";

    std::string number_transfers = RequestParameter("допустимое количество пересадок");;

    unsigned long value = std::strtoul(number_transfers.data(), nullptr, 10);
    return value > kMaxNumberOfTransfers ? kMaxNumberOfTransfers : value;
}

uint8_t InputManager::GetCityNumber() const {
    std::string number_transfers = RequestParameter("номер города");;

    unsigned long value = std::strtoul(number_transfers.data(), nullptr, 10);
    return value > kMaxNumberOfTransfers ? 0 : value;
}

uint64_t InputManager::GetMinTravelTime() const {
    std::cout << "\nВведите допустимое время поездки в минутах: \n";

    std::string number_transfers = RequestParameter("допустимое время поездки");;

    return std::strtoull(number_transfers.data(), nullptr, 10);
}


RequiredParameters InputManager::GetRequiredParameters() const {
    RequiredParameters parameters;

    parameters.key_ = key_;

    parameters.from_ = GetStationFrom();
    parameters.to_ = GetStationTo();
    
    while (parameters.from_ == parameters.to_) {
        std::cout << "\nТочка отправления равна точке прибытия, введите заново:\n";
        parameters.to_ = GetStationTo();
    }

    parameters.date_ = GetDate();

    return parameters;
}

OptionalParameters InputManager::GetOptionalParameters() const {
    OptionalParameters parameters;

    bool parameters_selected = true;

    while (parameters_selected) {


        std::cout << "\nВыберете, какие опциональные параметры хотите выбрать, или нажмите Enter, чтобы пропустить выбор: \n";
        std::cout << "1. Допустимые типы транспорта\n"
                     "2. Количество пересадок\n"
                     "3. Время отправления\n"
                     "4. Максимальное время в пути\n";


        std::string input = "";
        std::getline(std::cin, input);


        unsigned int parameter_number = std::strtoul(input.data(), nullptr, 10);
        

        switch (parameter_number) {
        case 1:
            if (!parameters.transport_types_.empty()) {
                std::cout << "\nТипы транстпорта уже существуют, выберите действие: \n";
                std::cout << "1. Добавить новые\n"
                             "2. Заменить существующие\n";


                std::string string_action = "";
                std::getline(std::cin, string_action);

                unsigned int action = std::strtoul(string_action.data(), nullptr, 10);


                switch (action) {
                case 1:
                    parameters.transport_types_.merge(GetTransportsTypes());
                    break;

                case 2:
                    parameters.transport_types_.clear();
                    parameters.transport_types_.merge(GetTransportsTypes());
                    break;

                default:
                    break;
                }

            } else {
                parameters.transport_types_.merge(GetTransportsTypes());
            }
            break;
        

        case 2:
            parameters.number_transfers_ = GetNumberOfTransfers();
            break;

        case 3:
            parameters.min_departure_time_ = GetTime();
            break;

        case 4:
            parameters.max_travel_time = GetMinTravelTime();
            break;
            
        default:
            parameters_selected = false;
            break;
        }
    }

    return parameters;
}



std::string InputManager::ResolveCityAmbiguity(const std::vector<std::string>& cities_names) const {
    std::cout << "Введенный вами город был не найден\n";
    std::cout << "Возможно, вы имели в виду: \n";
    std::cout << "Введите номер города или 0, если его тут нет: \n";


    for (int i = 0; i < cities_names.size(); ++i) {
        if (!cities_names[i].empty()) {
            std::cout << i + 1 << ". " << cities_names[i] << "\n";
        } else {
            break;
        }
    }


    uint8_t choice = GetCityNumber();

    if (choice != 0) {
        return cities_names[choice - 1];
    }

    return "";
}


uint64_t InputManager::GetNumber(uint64_t min_value, uint64_t max_value) const {
    std::string number = RequestParameter("номер");
    unsigned long value = std::strtoull(number.data(), nullptr, 10);

    while (value < min_value || value > max_value) {
        std::cout << "Данное значение не поддерживается\n";
        std::cout << "Введите значение от " << min_value << " до " << max_value << "\n";
        
        number = RequestParameter("номер");
        value = std::strtoull(number.data(), nullptr, 10);
    }

    return value;
}


RoutesSortType InputManager::GetRoutesSortType() const {
    std::cout << "\n";
    std::cout << "Выберите по какому параметру отсортировать маршрут\n";
    std::cout << "Выберите номер: \n";

    std::cout << "1. По времени отправления\n";
    std::cout << "2. По количеству пересадок\n";
    std::cout << "3. По времени в пути\n";

    return static_cast<RoutesSortType>(GetNumber(1, 3) - 1);

}


bool InputManager::ShouldContinue(const std::string& message) const {
    if (!message.empty()) {
        std::cout << "\n" << message;
    }
    std::cout << "\nВыберите действие: \n";
    std::cout << "1. Выбрать новый маршрут\n";
    std::cout << "2. Завершить работу\n";
    
    return !static_cast<bool>(GetNumber(1, 2) - 1);
}


bool InputManager::SpecifyRouteDetails() const {
    std::cout << "\nВыберите действие: \n";
    std::cout << "1. Уточнить детали маршрута\n";
    std::cout << "2. Не уточнять\n";
    
    return !static_cast<bool>(GetNumber(1, 2) - 1);
}

uint64_t InputManager::GetRouteNumber(size_t max_value) const {
    std::cout << "\nВыберите номер маршрута: ";
    return GetNumber(1, max_value) - 1;
}
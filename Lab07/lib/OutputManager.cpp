#include "OutputManager.h"
#include "JsonParser.h"
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <cstdint>
#include <cstddef>


namespace output_manager {

std::string FormatDateTime(const std::string& iso_time) {
    if (iso_time.length() < 16){ return iso_time; }
    
    std::string date_part = iso_time.substr(8, 2) + "." + iso_time.substr(5, 2);
    std::string time_part = iso_time.substr(11, 5);
    
    return time_part + " (" + date_part + ")";
}


std::string FormatDuration(uint64_t seconds) {
    uint64_t hours = seconds / 3600;
    uint64_t minutes = (seconds % 3600) / 60;
    
    if (hours > 0) {
        return std::to_string(hours) + " ч. " + std::to_string(minutes) + " мин.";
    }
    return std::to_string(minutes) + " мин.";
}


void DisplayShortList(const std::vector<Route>& routes, size_t start_index, size_t count) {
    if (routes.empty()) {
        std::cout << "\n❌ Маршрутов не найдено.\n";
        return;
    }

    size_t end_index = std::min(start_index + count, routes.size());
    std::cout << "\n============================================================================================";
    std::cout << "\n   🕒 НАЙДЕНО МАРШРУТОВ: " << routes.size();
    std::cout << "\n============================================================================================\n";

    for (size_t i = start_index; i < end_index; ++i) {
        const auto& route = routes[i];
        

        std::string date = (route.departure_time.length() >= 10) ? 
                           route.departure_time.substr(8, 2) + "." + route.departure_time.substr(5, 2) : "--.--";
        std::string time = (route.departure_time.length() >= 16) ? 
                           route.departure_time.substr(11, 5) : "--:--";


        std::cout << "\n [" << i + 1 << "]  📅 Дата: " << date << "   ⏰ Время: " << time << "\n";
        std::cout << " --------------------------------------------------------------------------------------------\n";


        std::cout << "  🛤️  Путь:\n      ";
        for (size_t j = 0; j < route.thread.size(); ++j) {
            std::cout << route.thread[j].from;

            std::cout << " ➡️   "; 
            if (j == route.thread.size() - 1) {
                std::cout << route.thread[j].to;
            }
        }
        std::cout << "\n\n";


        int hours = route.total_time_sec / 3600;
        int minutes = (route.total_time_sec % 3600) / 60;
        
        std::cout << "  ⏳  В пути:      " << hours << " ч. " << minutes << " мин.\n";
        std::cout << "  🔄  Пересадок: " << (int)route.transfers_count;

        if (route.transfers_count > 0) {
            std::cout << " (";
            for (size_t t = 0; t < route.transfers.size(); ++t) {
                std::cout << route.transfers[t].transfer_city << (t == route.transfers.size() - 1 ? "" : ", ");
            }
            std::cout << ")";
        }
        std::cout << "\n";

        std::cout << "\n============================================================================================\n";
    }

    if (end_index < routes.size()) {
        std::cout << "\n   >>> Показано " << end_index << " из " << routes.size();
    }
}



void DisplayCarrierInfo(const CarrierInfo& carrier) {
    std::cout << "      🏢 Перевозчик:  " << (carrier.title.empty() ? "Не указан" : carrier.title) << "\n";
    
    if (!carrier.url.empty() && carrier.url != "Не указан" && carrier.url != "Не указан") 
        std::cout << "      🌐 Сайт:        " << carrier.url << "\n";
    
    if (!carrier.phone.empty() && carrier.phone != "Не указан" && carrier.phone != "Не указан") 
        std::cout << "      📞 Телефон:     " << carrier.phone << "\n";
    
    if (!carrier.email.empty() && carrier.email != "Не указан" && carrier.email != "Не указан") 
        std::cout << "      📧 Email:       " << carrier.email << "\n";
}

void DisplayFullRoute(const Route& route) {
    std::cout << "\n============================================================================================";
    std::cout << "\n   🔍 ДЕТАЛЬНАЯ ИНФОРМАЦИЯ О МАРШРУТЕ";
    std::cout << "\n============================================================================================\n";

    std::cout << "   ⏳ Общее время в пути: " << FormatDuration(route.total_time_sec) << "\n";
    std::cout << "   🔄 Всего пересадок:    " << (int)route.transfers_count << "\n";
    std::cout << "--------------------------------------------------------------------------------------------\n";

    for (size_t i = 0; i < route.thread.size(); ++i) {
        const auto& seg = route.thread[i];

        std::string transport_icon = "🎫";
        std::string depart_word = "📅 Отправление:";
        
        if (seg.transport_type == "train") { transport_icon = "        🚂"; }
        else if (seg.transport_type == "bus") { transport_icon = "        🚌"; }
        else if (seg.transport_type == "suburban") { transport_icon = "        🚆"; }
        else if (seg.transport_type == "water") { transport_icon = "        🚢"; }
        else if (seg.transport_type == "plane" || seg.transport_type == "helicopter") {
            transport_icon = (seg.transport_type == "plane") ? "        ✈️" : "        🚁";
            depart_word = "        📅 Вылет:      "; 
        }


        if (i != 0) std::cout << "\n   --------------------------------------------------------\n";
        std::cout << "\n   " << transport_icon << " СЕГМЕНТ #" << i + 1 << " (" << seg.transport_type << ")\n";
        std::cout << "   --------------------------------------------------------\n";
        
        std::cout << "      📍 Откуда:      " << seg.from << "\n";
        std::cout << "      " << depart_word << " " << FormatDateTime(seg.dep_time) << "\n";
        std::cout << "      🏁 Куда:        " << seg.to << "\n";
        std::cout << "      📅 Прибытие:    " << FormatDateTime(seg.arr_time) << "\n";
        

        uint64_t duration = seg.duration_sec;
        if (duration == 0) {
            duration = json_parser::GetTravelTime(seg.dep_time, seg.arr_time);
        }
        
        std::cout << "      ⏱️  В пути:      " << FormatDuration(duration) << "\n";
        
        DisplayCarrierInfo(seg.carrier);

        if (i < route.transfers.size()) {
            std::cout << "\n   --------------------------------------------------------";
            const auto& trans = route.transfers[i];
            std::cout << "\n   >>>> 🚉 ПЕРЕСАДКА: " << trans.transfer_city << " <<<<\n";
            std::cout << "   >>>> ⏳ Ожидание:  " << FormatDuration(trans.wait_minutes * 60);
        }
    }

    std::cout << "\n============================================================================================\n";
}

}
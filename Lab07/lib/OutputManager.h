#pragma once
#include "JsonParser.h"
#include <vector>
#include <string>

namespace output_manager {

std::string FormatDateTime(const std::string& iso_time);

std::string FormatDuration(uint64_t seconds);

void DisplayShortList(const std::vector<Route>& routes, size_t start_indx, size_t count);
void DisplayCarrierInfo(const CarrierInfo& carrier);
void DisplayFullRoute(const Route& route);

} // namespace output_manager
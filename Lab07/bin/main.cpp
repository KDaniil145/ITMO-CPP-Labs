#include "../lib/InputManager.h"
#include "../lib/ApiClient.h"
#include "../lib/StorageManager.h"
#include "../lib/RussianStringUtil.h"
#include "../lib/JsonParser.h"
#include "../lib/CityManager.h"
#include "../lib/OutputManager.h"
#include "../lib/Application.h"
#include <iostream>
#include <string>
#include <vector>
#include <set>
#include <map>
#include <cpr/cpr.h>
#include <nlohmann/json.hpp>



int main() {
    Application apl;
    return apl.Run();
}

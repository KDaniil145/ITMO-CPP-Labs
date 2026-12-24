#ifdef _WIN32
#include <windows.h>
#endif

#include <iostream>
#include "TravelApp.h"


int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    try {
        TravelApp app;
        app.Run();
    } catch (const std::exception& exception) {
        std::cerr << "Ошибка: " << exception.what() << '\n';
        return 1;
    }

    return 0;
}
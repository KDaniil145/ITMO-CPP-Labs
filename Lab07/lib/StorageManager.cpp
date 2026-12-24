#include "StorageManager.h"
#include "RussianStringUtil.h"

#include <cstdint>
#include <chrono>
#include <filesystem>
#include <string>
#include <fstream>
#include <expected>



StorageManager::StorageManager() {
    cache_path_ = std::filesystem::current_path() / "cache";
    cities_cache_path_ = cache_path_ / "cities.json";
    requests_cache_path_ = cache_path_ / "requests";
    
    CreateCacheFiles();
}


std::string StorageManager::GetRequestKey(const std::string& from, const std::string& to, const std::string& date) {
    return from + "_" + to + "_" + date + ".json";
}


std::expected<void, std::string> StorageManager::SaveRawData(const std::string& file_name, const std::string& data) const {

    std::ofstream file(cache_path_ / file_name);
    
    if (!file.is_open()) {
        return std::unexpected("Не удалось создать файл для записи: " + file_name);
    }

    file << data;
    file.close();

    if (file.fail()) {
        return std::unexpected("Ошибка при записи записи данных в файл: " + file_name);
    }

    return {};
}



std::expected<std::string, std::string> StorageManager::LoadRawData(const std::string& file_name) const {
    std::ifstream file(cache_path_ / file_name, std::ios::binary | std::ios::ate);

    if (!file.is_open()) {
        return std::unexpected("Невозможно открыть файл");
    }

    std::streamsize size = file.tellg();

    if (size <= 0) {
        return std::string("{}");
    }

    if (size > 20 * 1024 * 1024) {
        return std::unexpected("Файл слишком большого размера, его невозможно загрузить");
    }

    file.seekg(0, std::ios::beg);
    std::string buffer(size, '\0');

    if (file.read(buffer.data(), size)) {
        return buffer;
    }
    return std::unexpected("Ошибка при чтении файла: " + file_name);
}


void StorageManager::CreateCacheFiles() const {

    std::filesystem::create_directories(cache_path_);
    std::filesystem::create_directories(requests_cache_path_);

    if (!std::filesystem::exists(cities_cache_path_)) {
        std::ofstream file(cities_cache_path_);
        file << "{}";
    }  
}


std::expected<std::string, std::string> StorageManager::GetCitiesCache() const {
    return LoadRawData("cities.json");
}



bool StorageManager::IsOutdatedRequest(const std::filesystem::path& path, size_t max_minutes_lifitime_file) const {

    std::filesystem::path full_path = path.is_absolute() ? path : cache_path_ / path;
    
    if (!std::filesystem::exists(full_path)) {
        return false; 
    }

    auto last_change = std::filesystem::last_write_time(full_path);
    auto now = std::filesystem::file_time_type::clock::now();

    auto difference_time = std::chrono::duration_cast<std::chrono::minutes>(now - last_change);

    return difference_time.count() > max_minutes_lifitime_file;
}


void StorageManager::CleanOldRequestsCache(size_t max_minutes_lifitime_file) const {

    if (!std::filesystem::exists(requests_cache_path_)) { 
        return;
    }

    auto directory = std::filesystem::directory_iterator(requests_cache_path_);

    for (const auto& file : directory) {
        if (file.is_regular_file()) {
            if (IsOutdatedRequest(file.path(), max_minutes_lifitime_file)) {
                std::filesystem::remove(file.path());
            }
        }
    }
}
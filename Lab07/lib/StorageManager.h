#pragma once
#include <filesystem>
#include <cstdint>
#include <string>
#include <expected>


class StorageManager {
private:
    std::filesystem::path cache_path_;
    std::filesystem::path cities_cache_path_;
    std::filesystem::path requests_cache_path_;
    
    void CreateCacheFiles() const;
    
public:

    StorageManager();

    static std::string GetRequestKey(const std::string& from, const std::string& to, const std::string& date);

    std::expected<void, std::string> SaveRawData(const std::string& file_name, const std::string& data) const;

    std::expected<std::string, std::string> LoadRawData(const std::string& file_name) const;
    std::expected<std::string, std::string> GetCitiesCache() const;

    bool IsOutdatedRequest(const std::filesystem::path& full_path, size_t max_minutes_lifitime_file = 15) const;

    void CleanOldRequestsCache(size_t max_minutes_lifitime_file = 15) const;
    
};
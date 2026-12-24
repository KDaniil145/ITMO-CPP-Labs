#pragma once
#include "coder.h"
#include "infocoder.h"
#include <cstring>
#include <vector>


class Archiver {

private:
    static const std::size_t kBufferSize;

    ArchiveHeader header_;
    std::vector<FileMetadata> files_metadata_;

    void LoadArchive(const std::string& archive_path) ;
    
public: 
    Archiver();

    void CreateArchive(const std::string& archive_path, 
                        int data_bytes, bool is_extended) ;
    void AddFile(const std::string& archive_path, const std::string& file_path) ;
    void ExtractFile(const std::string& archive_path, const std::string& filename, bool all_files) ;
    void ListFiles(const std::string& archive_path) const ;
    void DeleteFile(const std::string& archive_path, const std::string& filename) ;
    void MergeArchives(const std::string& archive1_path, const std::string& archive2_path, 
                        const std::string& merged_archive_path) ;
};
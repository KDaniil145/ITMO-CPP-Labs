#include "archiver.h"
#include "coder.h"
#include "infocoder.h"

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <ios>
#include <iostream>
#include <string>
#include <vector>
#include <filesystem>
#include <fstream>



const std::size_t Archiver::kBufferSize = 64 * 1024;

void Archiver::LoadArchive(const std::string& archive_path) {
    std::ifstream archive(archive_path, std::ios::binary);
    if (!archive) {
        std::cerr << "Can't open archive\n";
        return;
    }
    
    FileInfoCoder coder;
    archive.seekg(0);
    header_ = coder.ReadAndDecodeHeader(archive);
    
    files_metadata_.clear();
    uint64_t current_metadata_pos = kEncodedHeaderSize;
    
    for (uint32_t i = 0; i < header_.count_files; ++i) {
        archive.seekg(current_metadata_pos);
        FileMetadata meta = coder.ReadAndDecodeMetadata(archive);
        files_metadata_.push_back(meta);
        current_metadata_pos = meta.next_metadata_offset;
    }
}


Archiver::Archiver() = default;


void Archiver::CreateArchive(const std::string& archive_path, 
                    int data_bytes, bool is_extended) {
    
    std::string archive_name = std::filesystem::path(archive_path).filename().string();
    strncpy(header_.archive_name, archive_name.c_str(), sizeof(header_.archive_name) - 1);
    header_.data_bytes = data_bytes;
    header_.is_extended = is_extended;
    header_.count_files = 0;
    header_.last_data_offset = kEncodedHeaderSize;
    files_metadata_.clear();

    std::ofstream archive(archive_path, std::ios::binary);
    if (!archive) {
        std::cerr << "Can't create archive\n";
        return;
    }
    
    FileInfoCoder coder;
    coder.EncodeAndWriteHeader(archive, header_);
}

void Archiver::AddFile(const std::string& archive_path, const std::string& file_path) {
    LoadArchive(archive_path);
    
    std::string file_name = std::filesystem::path(file_path).filename().string();
    for (const FileMetadata& meta : files_metadata_) {
        if (meta.file_name == file_name) {
            DeleteFile(archive_path, file_name);
            LoadArchive(archive_path);
            break;
        }
    }

    std::fstream archive(archive_path, std::ios::binary | std::ios::in | std::ios::out);
    if (!archive) {
        std::cerr << "Can't open archive for writing\n";
        return;
    }
    
    FileInfoCoder coder;
    
    archive.seekp(0, std::ios::end);
    uint64_t metadata_position = archive.tellp();
    
    FileMetadata meta;
    strncpy(meta.file_name, file_name.c_str(), sizeof(meta.file_name) - 1);
    
    coder.EncodeAndWriteMetadata(archive, meta);
    
    uint64_t data_start = archive.tellp();
    
    std::ifstream input_file(file_path, std::ios::binary);
    if (!input_file) {
        std::cerr << "Can't open input file\n";
        return;
    }
    
    StreamEncoder encoder(header_.data_bytes, header_.is_extended);
    StreamEncoder::EncodingResult encode_result = encoder.EncodeFileAndGetResult(input_file, archive);
    
    uint64_t data_end = archive.tellp();
    
    archive.seekp(metadata_position);

    meta.original_size = encode_result.original_size;
    meta.encoded_size = encode_result.encoded_size;
    meta.data_offset = data_start;
    meta.next_metadata_offset = data_end;
    
    coder.EncodeAndWriteMetadata(archive, meta);
    
    ++header_.count_files;
    header_.last_data_offset = data_end;
    
    archive.seekp(0);
    coder.EncodeAndWriteHeader(archive, header_);
    
    files_metadata_.push_back(meta);
}

void Archiver::ExtractFile(const std::string& archive_path, const std::string& file_name, bool all_files) {
    LoadArchive(archive_path);
    std::string filename = std::filesystem::path(file_name).filename().string();

    for (const FileMetadata& meta : files_metadata_) {
        if (meta.file_name == filename || all_files) {
            std::string output_file = std::string(meta.file_name);
            
            std::ifstream archive(archive_path, std::ios::binary);
            if (!archive) {
                std::cerr << "Can't open archive for reading\n";
                return;
            }
            
            archive.seekg(meta.data_offset);
            std::ofstream output(output_file, std::ios::binary);
            if (!output) {
                std::cerr << "Can't create output file\n";
                if (!all_files) return;
                else continue;
            }
            
            StreamDecoder decoder(header_.data_bytes, header_.is_extended);
            decoder.DecodeFile(archive, output, meta.original_size);

            if (!all_files) return;
        }
    }
}


void Archiver::ListFiles(const std::string& archive_path) const {
    std::ifstream archive(archive_path, std::ios::binary);
    if (!archive) {
        std::cerr << "Can't open archive\n";
        return;
    }
    
    FileInfoCoder coder;
    archive.seekg(0);
    ArchiveHeader header = coder.ReadAndDecodeHeader(archive);
    
    uint64_t current_metadata_pos = archive.tellg();
    
    for (uint32_t i = 0; i < header.count_files; ++i) {        
        archive.seekg(current_metadata_pos);
        FileMetadata meta = coder.ReadAndDecodeMetadata(archive);
        
        std::cout << meta.file_name << '\n';
        current_metadata_pos = meta.next_metadata_offset;
    }
    
}

void Archiver::DeleteFile(const std::string& archive_path, const std::string& file_name) {
    LoadArchive(archive_path);
    std::string filename = std::filesystem::path(file_name).filename().string();

    uint64_t deleted_block_size = 0;
    FileMetadata deleted_meta;
    bool found = false;
    for (const FileMetadata& meta : files_metadata_) {
        if (meta.file_name == filename) {
            found = true;
            deleted_meta = meta;
            deleted_block_size = kEncodedMetadataSize + meta.encoded_size;
            break;
        }
    }
    
    if (!found) {
        std::cerr << "File not found in archive\n";
        return;
    }

    FileInfoCoder coder;
    std::ifstream old_archive(archive_path, std::ios::binary);
    std::string temp_path = archive_path + ".tmp";
    
    std::ofstream temp_archive(temp_path, std::ios::binary);
    
    ArchiveHeader new_header = coder.ReadAndDecodeHeader(old_archive);
    --new_header.count_files;
    new_header.last_data_offset -= deleted_block_size;
    
    coder.EncodeAndWriteHeader(temp_archive, new_header);
    
    bool after_deleted = false;
    for (const FileMetadata& meta : files_metadata_) {
        if (std::string(meta.file_name) == filename) {
            after_deleted = true;
            continue;
        }
        
        FileMetadata new_meta = meta;
        
        if (after_deleted) {
            new_meta.data_offset -= deleted_block_size;
            new_meta.next_metadata_offset -= deleted_block_size;
        }
        
        coder.EncodeAndWriteMetadata(temp_archive, new_meta);
        
        old_archive.seekg(meta.data_offset);


        uint64_t encoded_size = meta.encoded_size;
        std::vector<char> buffer(kBufferSize);

        uint64_t bytes_copied = 0;
        while (bytes_copied < encoded_size) {
            std::size_t chunk_size = std::min(kBufferSize, encoded_size - bytes_copied);
            old_archive.read(buffer.data(), chunk_size);
            temp_archive.write(buffer.data(), chunk_size);
            bytes_copied += chunk_size;
        }
    }
    
    old_archive.close();
    temp_archive.close();
    
    std::remove(archive_path.c_str());
    std::rename(temp_path.c_str(), archive_path.c_str());
}


    
void Archiver::MergeArchives(const std::string& archive1_path, const std::string& archive2_path, 
                    const std::string& merged_archive_path) {
    Archiver archive1, archive2;
    archive1.LoadArchive(archive1_path);
    archive2.LoadArchive(archive2_path);

    CreateArchive(merged_archive_path, archive1.header_.data_bytes, archive1.header_.is_extended);
    
    if (archive1.header_.data_bytes != archive2.header_.data_bytes) {
        std::cout << "Archive created with first archive's data bytes\n";
    }
    if (archive1.header_.is_extended != archive2.header_.is_extended    ) {
        std::cout << "Archive created with first archive's extended\n";
    }

    std::vector<FileMetadata> files1 = archive1.files_metadata_;
    std::vector<FileMetadata> files2 = archive2.files_metadata_;

    for (const FileMetadata& meta : files1) {
        archive1.ExtractFile(archive1_path, meta.file_name, false);
        AddFile(merged_archive_path, meta.file_name);
        std::remove(meta.file_name);
    }

    for (const FileMetadata& meta : files2) {       
        archive2.ExtractFile(archive2_path, meta.file_name, false);
        AddFile(merged_archive_path, meta.file_name);
        std::remove(meta.file_name);
    }
}

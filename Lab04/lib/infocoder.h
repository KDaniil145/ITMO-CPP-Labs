#pragma once
#include <cstdint>
#include <fstream>
#include <iostream>
#include <vector>
#include "hamming.h"

const size_t kBytesInEncodedInfo = 2;
const size_t kMaxPathLenth = 256;

#pragma pack(push, 1)
struct FileMetadata {
    uint64_t original_size = 0;
    uint64_t encoded_size = 0;
    uint64_t data_offset = 0;
    uint64_t next_metadata_offset = 0;    
    char file_name[kMaxPathLenth] {};
};
const size_t kMetadataSize = sizeof(FileMetadata);
const size_t kEncodedMetadataSize = kMetadataSize * kBytesInEncodedInfo;


struct ArchiveHeader {
    char archive_name[kMaxPathLenth] {};
    uint32_t count_files = 0;
    uint64_t last_data_offset = 0;
    int data_bytes = 0;
    bool is_extended = false;
};
const size_t kHeaderSize = sizeof(ArchiveHeader);
const size_t kEncodedHeaderSize = kHeaderSize * kBytesInEncodedInfo;
#pragma pack(pop)



class FileInfoCoder {
private:
    HammingCoder hamming_coder_;

    std::vector<char> SerializeMetadata(const FileMetadata& metadata) const ;
    std::vector<char> SerializeHeader(const ArchiveHeader& header) const ;

    FileMetadata DeserializeMetadata(const std::vector<char>& bytes) const ;
    ArchiveHeader DeserializeHeader(const std::vector<char>& bytes) const ;

public:
    FileInfoCoder ();

    void EncodeAndWriteMetadata(std::ostream& output, const FileMetadata& metadata) const ;
    void EncodeAndWriteHeader(std::ostream& output, const ArchiveHeader& header) const ;

    FileMetadata ReadAndDecodeMetadata(std::istream& input) const ;
    ArchiveHeader ReadAndDecodeHeader(std::istream& input) const ;
};
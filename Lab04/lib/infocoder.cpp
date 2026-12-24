#include "infocoder.h"
#include <cstdint>
#include <istream>
#include <ostream>
#include <vector>

std::vector<char> FileInfoCoder::SerializeMetadata(const FileMetadata& metadata) const {
    std::vector<char> metadata_bytes(kMetadataSize, 0);
    int index = 0;

    for (int i = sizeof(metadata.original_size) - 1; i >= 0; --i) {
        metadata_bytes[index] = (metadata.original_size >> (i * 8)) & 0xFF;
        ++index;
    }
    for (int i = sizeof(metadata.encoded_size) - 1; i >= 0; --i) {
        metadata_bytes[index] = (metadata.encoded_size >> (i * 8)) & 0xFF;
        ++index;
    }
    for (int i = sizeof(metadata.data_offset) - 1; i >= 0; --i) {
        metadata_bytes[index] = (metadata.data_offset >> (i * 8)) & 0xFF;
        ++index;
    }
    for (int i = sizeof(metadata.next_metadata_offset) - 1; i >= 0; --i) {
        metadata_bytes[index] = (metadata.next_metadata_offset >> (i * 8)) & 0xFF;
        ++index;
    }
    for (int i = 0; i < sizeof(metadata.file_name); ++i) {
        metadata_bytes[index] = metadata.file_name[i];
        ++index;
    }
    return metadata_bytes;
}

std::vector<char> FileInfoCoder::SerializeHeader(const ArchiveHeader& header) const {
    std::vector<char> header_bytes(kHeaderSize, 0);
    int index = 0;

    for (int i = 0; i < sizeof(header.archive_name); ++i) {
        header_bytes[index] = header.archive_name[i];
        ++index;
    }
    for (int i = sizeof(header.count_files) - 1; i >= 0; --i) {
        header_bytes[index] = (header.count_files >> (i * 8)) & 0xFF;
        ++index;
    }
    for (int i = sizeof(header.last_data_offset) - 1; i >= 0; --i) {
        header_bytes[index] = (header.last_data_offset >> (i * 8)) & 0xFF;
        ++index;
    }
    for (int i = sizeof(header.data_bytes) - 1; i >= 0; --i) {
        header_bytes[index] = (header.data_bytes >> (i * 8)) & 0xFF;
        ++index;
    }
    header_bytes[index] = header.is_extended ? 1 : 0;
    return header_bytes;
}


FileMetadata FileInfoCoder::DeserializeMetadata(const std::vector<char>& bytes) const {
    FileMetadata metadata;
    int index = 0;
    uint8_t new_bytes = bytes[0];
    
    metadata.original_size = 0;
    for (int i = sizeof(metadata.original_size) - 1; i >= 0; --i) {
        metadata.original_size |= (static_cast<uint64_t>(static_cast<uint8_t>(bytes[index])) << (i * 8));
        ++index;
    }
    metadata.encoded_size = 0;
    for (int i = sizeof(metadata.encoded_size) - 1; i >= 0; --i) {
        metadata.encoded_size |= (static_cast<uint64_t>(static_cast<uint8_t>(bytes[index])) << (i * 8));
        ++index;
    }
    metadata.data_offset = 0;
    for (int i = sizeof(metadata.data_offset) - 1; i >= 0; --i) {
        metadata.data_offset |= (static_cast<uint64_t>(static_cast<uint8_t>(bytes[index])) << (i * 8));
        ++index;
    }
    metadata.next_metadata_offset = 0;
    for (int i = sizeof(metadata.next_metadata_offset) - 1; i >= 0; --i) {
        metadata.next_metadata_offset |= (static_cast<uint64_t>(static_cast<uint8_t>(bytes[index])) << (i * 8));
        ++index;
    }
    for (int i = 0; i < sizeof(metadata.file_name); ++i) {
        metadata.file_name[i] = bytes[index];
        ++index;
    }
    return metadata;
}

ArchiveHeader FileInfoCoder::DeserializeHeader(const std::vector<char>& bytes) const {
    ArchiveHeader header;
    int index = 0;
    
    for (int i = 0; i < sizeof(header.archive_name); ++i) {
        header.archive_name[i] = bytes[index];
        ++index;
    }
    header.count_files = 0;
    for (int i = sizeof(header.count_files) - 1; i >= 0; --i) {
        header.count_files |= (static_cast<uint32_t>(static_cast<uint8_t>(bytes[index])) << (i * 8));
        ++index;
    }
    header.last_data_offset = 0;
    for (int i = sizeof(header.last_data_offset) - 1; i >= 0; --i) {
        header.last_data_offset |= (static_cast<uint64_t>(static_cast<uint8_t>(bytes[index])) << (i * 8));
        ++index;
    }
    header.data_bytes = 0;
    for (int i = sizeof(header.data_bytes) - 1; i >= 0; --i) {
        header.data_bytes |= (static_cast<int32_t>(static_cast<uint8_t>(bytes[index])) << (i * 8));
        ++index;
    }
    header.is_extended = (bytes[index] != 0);
    
    return header;
}


FileInfoCoder::FileInfoCoder () : hamming_coder_(1, true) {}

void FileInfoCoder::EncodeAndWriteMetadata(std::ostream& output, const FileMetadata& metadata) const {
    std::vector<char> bytes = SerializeMetadata(metadata);
    
    for (int i = 0; i < kMetadataSize; ++i) {
        std::vector<char> single_byte(1, bytes[i]);
        std::vector<char> encoded_data = hamming_coder_.EncodeBlock(single_byte);
        output.write(encoded_data.data(), kBytesInEncodedInfo);
    }
}

FileMetadata FileInfoCoder::ReadAndDecodeMetadata(std::istream& input) const {
    std::vector<char> decoded_bytes;
    
    for (int i = 0; i < kMetadataSize; ++i) {
        std::vector<char> encoded_data(kBytesInEncodedInfo);
        input.read(encoded_data.data(), kBytesInEncodedInfo);
        
        std::vector<char> decoded_data = hamming_coder_.DecodeBlock(encoded_data);
        decoded_bytes.push_back(decoded_data[0]);
    }
    
    return DeserializeMetadata(decoded_bytes);
} 
    void FileInfoCoder::EncodeAndWriteHeader(std::ostream& output, const ArchiveHeader& header) const {
        std::vector<char> bytes = SerializeHeader(header);
        
        for (int i = 0; i < kHeaderSize; ++i) {
            std::vector<char> single_byte(1, bytes[i]);
            std::vector<char> encoded_data = hamming_coder_.EncodeBlock(single_byte);
            output.write(encoded_data.data(), kBytesInEncodedInfo);
        }
    }

ArchiveHeader FileInfoCoder::ReadAndDecodeHeader(std::istream& input) const {
    std::vector<char> decoded_bytes;
    
    for (int i = 0; i < kHeaderSize; ++i) {
        std::vector<char> encoded_data(kBytesInEncodedInfo);
        input.read(encoded_data.data(), kBytesInEncodedInfo);
        
        std::vector<char> decoded_data = hamming_coder_.DecodeBlock(encoded_data);
        decoded_bytes.push_back(decoded_data[0]);
    }
    
    return DeserializeHeader(decoded_bytes);
}
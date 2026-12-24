#pragma once


template<typename Stream, typename Delim>
class Write {
    Stream& output_stream_;
    Delim delimiter_;

public:
    Write(Stream& out_stream_, Delim delimiter)
    : output_stream_(out_stream_), delimiter_(delimiter) {}


    template<typename LeftRange>
    auto ApplyToRange(LeftRange&& left_range) {

        for (auto&& value : left_range) {
            output_stream_ << value;
            output_stream_ << delimiter_;
        }

        return std::forward<LeftRange>(left_range);
    }
};


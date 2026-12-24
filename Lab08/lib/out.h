#pragma once


template<typename Stream>
class Out {
private:
    Stream& output_stream_;

public:
    Out(Stream& out_stream_)
    : output_stream_(out_stream_) {}


    template<typename LeftRange>
    Stream& ApplyToRange(LeftRange&& left_range) {
        for (auto&& value : left_range) {
            output_stream_ << value;
        }

        return output_stream_;
    }
};


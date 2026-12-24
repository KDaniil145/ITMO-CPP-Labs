#pragma once
#include <variant>
#include <string>
#include <vector>


struct Nil {};

struct Number {
    long long value;
};

struct SimpleString {
    std::string value;
};

struct BulkString {
    std::string value;
};

struct Error {
    std::string message;
};

struct ArrayHelper;

struct Array {
    std::vector<ArrayHelper> values;
};

using Response = std::variant<Nil, Number, SimpleString, BulkString, Error, Array>;

struct ArrayHelper {
    Response response;
};

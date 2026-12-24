#include <gtest/gtest.h>
#include <sstream>
#include "lib/number.h"


TEST(OutputStream, BasicOutput) {
    Int2025T a = FromInt(42);
    std::stringstream ss;
    ss << a;
    std::string result = ss.str();
    EXPECT_FALSE(result.empty());
}

TEST(OutputStream, NegativeNumberOutput) {
    Int2025T a = FromInt(-42);
    std::stringstream ss;
    ss << a;
    std::string result = ss.str();
    EXPECT_FALSE(result.empty());
}

TEST(OutputStream, ZeroOutput) {
    Int2025T zero = FromInt(0);
    std::stringstream ss;
    ss << zero;
    std::string result = ss.str();
    EXPECT_FALSE(result.empty());
}

TEST(OutputStream, LargeNumberOutput) {
    Int2025T large = FromString("12345678901234567890123456789012345678901234567890");
    std::stringstream ss;
    ss << large;
    std::string result = ss.str();
    EXPECT_FALSE(result.empty());
}

TEST(OutputStream, VeryLargeNumberOutput) {
    Int2025T very_large = FromString("123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890");
    std::stringstream ss;
    ss << very_large;
    std::string result = ss.str();
    EXPECT_FALSE(result.empty());
}

TEST(OutputStream, MultipleOutputToSameStream) {
    Int2025T a = FromInt(123);
    Int2025T b = FromInt(456);
    std::stringstream ss;
    ss << a << " " << b;
    std::string result = ss.str();
    EXPECT_FALSE(result.empty());
}

TEST(OutputStream, OutputConsistency) {
    Int2025T a = FromInt(42);
    Int2025T b = FromInt(42);

    std::stringstream ss1, ss2;
    ss1 << a;
    ss2 << b;

    EXPECT_EQ(ss1.str(), ss2.str());
}

TEST(OutputStream, OutputInequalityFromInt) {
    Int2025T a = FromInt(566);
    Int2025T b = FromInt(239);

    std::stringstream ss1, ss2;
    ss1 << a;
    ss2 << b;
    EXPECT_FALSE(ss1.str() == ss2.str());
}

TEST(OutputStream, OutputInequalityFromString) {
    Int2025T a = FromString("5661234567890566");
    Int2025T b = FromString("5661234567890567");

    std::stringstream ss1, ss2;
    ss1 << a;
    ss2 << b;
    EXPECT_FALSE(ss1.str() == ss2.str());
}

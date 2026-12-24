#include <gtest/gtest.h>
#include "lib/number.h"


TEST(Equality, SameSmallNumbers) {
    Int2025T a = FromInt(42);
    Int2025T b = FromInt(42);
    EXPECT_TRUE(a == b);
}

TEST(Equality, DifferentSmallNumbers) {
    Int2025T a = FromInt(42);
    Int2025T c = FromInt(43);
    EXPECT_FALSE(a == c);
}

TEST(Equality, SameLargeNumbers) {
    Int2025T d = FromString("12345678901234567890");
    Int2025T e = FromString("12345678901234567890");
    EXPECT_TRUE(d == e);
}

TEST(Equality, DifferentLargeNumbers) {
    Int2025T d = FromString("12345678901234567890");
    Int2025T f = FromString("12345678901234567891");
    EXPECT_FALSE(d == f);
}


TEST(Inequality, SameSmallNumbers) {
    Int2025T a = FromInt(42);
    Int2025T b = FromInt(42);
    EXPECT_FALSE(a != b);
}

TEST(Inequality, DifferentSmallNumbers) {
    Int2025T a = FromInt(42);
    Int2025T c = FromInt(43);
    EXPECT_TRUE(a != c);
}

TEST(Inequality, SameLargeNumbers) {
    Int2025T d = FromString("12345678901234567890");
    Int2025T e = FromString("12345678901234567890");
    EXPECT_FALSE(d != e);
}

TEST(Inequality, DifferentLargeNumbers) {
    Int2025T d = FromString("12345678901234567890");
    Int2025T f = FromString("12345678901234567891");
    EXPECT_TRUE(d != f);
}


TEST(ZeroComparison, IntAndStringZero) {
    Int2025T zero1 = FromInt(0);
    Int2025T zero2 = FromString("0");
    EXPECT_TRUE(zero1 == zero2);
}

TEST(ZeroComparison, IntAndNegativeStringZero) {
    Int2025T zero1 = FromInt(0);
    Int2025T zero3 = FromString("-0");
    EXPECT_TRUE(zero1 == zero3);
}

TEST(ZeroComparison, StringAndNegativeStringZero) {
    Int2025T zero2 = FromString("0");
    Int2025T zero3 = FromString("-0");
    EXPECT_TRUE(zero2 == zero3);
}


TEST(SignComparison, PositiveVsNegative) {
    Int2025T positive = FromInt(42);
    Int2025T negative = FromInt(-42);
    EXPECT_TRUE(positive != negative);
}

TEST(SignComparison, PositiveVsZero) {
    Int2025T positive = FromInt(42);
    Int2025T zero = FromInt(0);
    EXPECT_TRUE(positive != zero);
}

TEST(SignComparison, NegativeVsZero) {
    Int2025T negative = FromInt(-42);
    Int2025T zero = FromInt(0);
    EXPECT_TRUE(negative != zero);
}


TEST(LargeNumberComparison, SameVeryLargeNumbers) {
    Int2025T large1 = FromString("999999999999999999999999999999");
    Int2025T large2 = FromString("999999999999999999999999999999");
    EXPECT_TRUE(large1 == large2);
}

TEST(LargeNumberComparison, DifferentVeryLargeNumbers) {
    Int2025T large1 = FromString("999999999999999999999999999999");
    Int2025T large3 = FromString("999999999999999999999999999998");
    EXPECT_TRUE(large1 != large3);
}

TEST(LargeNumberComparison, DifferentVeryLargeNumbersNotEqual) {
    Int2025T large1 = FromString("999999999999999999999999999999");
    Int2025T large3 = FromString("999999999999999999999999999998");
    EXPECT_FALSE(large1 == large3);
}
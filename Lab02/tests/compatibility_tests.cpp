#include <gtest/gtest.h>
#include "lib/number.h"


TEST(ConversionCompatibility, IntAndString42) {
    Int2025T from_int_42 = FromInt(42);
    Int2025T from_string_42 = FromString("42");
    EXPECT_TRUE(from_int_42 == from_string_42);
}

TEST(ConversionCompatibility, IntAndStringNegative100) {
    Int2025T from_int_neg = FromInt(-100);
    Int2025T from_string_neg = FromString("-100");
    EXPECT_TRUE(from_int_neg == from_string_neg);
}

TEST(ConversionCompatibility, IntAndStringZero) {
    Int2025T from_int_zero = FromInt(0);
    Int2025T from_string_zero = FromString("0");
    EXPECT_TRUE(from_int_zero == from_string_zero);
}

TEST(ConversionCompatibility, MixedArithmeticAddition) {
    Int2025T a = FromInt(10);
    Int2025T b = FromString("20");
    Int2025T expected = FromInt(30);
    Int2025T result = a + b;
    EXPECT_TRUE(result == expected);
}

TEST(ConversionCompatibility, MixedArithmeticSubtraction) {
    Int2025T c = FromString("100");
    Int2025T d = FromInt(50);
    Int2025T expected2 = FromInt(50);
    Int2025T result2 = c - d;
    EXPECT_TRUE(result2 == expected2);
}

TEST(ConversionCompatibility, LimitValueINT32_MAX) {
    Int2025T max_from_int = FromInt(2147483647);
    Int2025T max_from_string = FromString("2147483647");
    EXPECT_TRUE(max_from_int == max_from_string);
}

TEST(ConversionCompatibility, LimitValueINT32_MIN) {
    Int2025T min_from_int = FromInt(-2147483648);
    Int2025T min_from_string = FromString("-2147483648");
    EXPECT_TRUE(min_from_int == min_from_string);
}

TEST(ConversionCompatibility, MixedComparisonEqual) {
    Int2025T int_val = FromInt(123);
    Int2025T str_val = FromString("123");
    EXPECT_TRUE(int_val == str_val);
}

TEST(ConversionCompatibility, MixedComparisonNotEqual) {
    Int2025T int_val = FromInt(123);
    Int2025T different_str = FromString("124");
    EXPECT_FALSE(int_val == different_str);
    EXPECT_TRUE(int_val != different_str);
}

TEST(ConversionCompatibility, MixedComparisonNotEqualReverse) {
    Int2025T int_val = FromInt(123);
    Int2025T str_val = FromString("123");
    EXPECT_FALSE(int_val != str_val);
}

TEST(ConversionCompatibility, CrossTypeArithmeticChain) {
    Int2025T a = FromInt(10);
    Int2025T b = FromString("5");
    Int2025T c = FromInt(2);
    Int2025T d = FromString("3");

    // (10 + 5) * 2 - 3 = 15 * 2 - 3 = 30 - 3 = 27
    Int2025T result = ((a + b) * c) - d;
    Int2025T expected = FromInt(27);
    EXPECT_TRUE(result == expected);
}

TEST(ConversionCompatibility, StringFormatNormal) {
    Int2025T normal = FromString("42");
    Int2025T from_int_val = FromInt(42);
    EXPECT_TRUE(normal == from_int_val);
}

TEST(ConversionCompatibility, StringFormatWithPlus) {
    Int2025T with_plus = FromString("+42");
    Int2025T from_int_val = FromInt(42);
    EXPECT_TRUE(with_plus == from_int_val);
}

TEST(ConversionCompatibility, StringFormatWithLeadingZeros) {
    Int2025T with_zeros = FromString("000042");
    Int2025T from_int_val = FromInt(42);
    EXPECT_TRUE(with_zeros == from_int_val);
}

TEST(ConversionCompatibility, StringFormatCrossComparison) {
    Int2025T normal = FromString("42");
    Int2025T with_plus = FromString("+42");
    Int2025T with_zeros = FromString("000042");

    EXPECT_TRUE(normal == with_plus);
    EXPECT_TRUE(normal == with_zeros);
}

TEST(ConversionCompatibility, ZeroIntToString) {
    Int2025T zero_int = FromInt(0);
    Int2025T zero_string = FromString("0");
    EXPECT_TRUE(zero_int == zero_string);
}

TEST(ConversionCompatibility, ZeroNegativeString) {
    Int2025T zero_int = FromInt(0);
    Int2025T zero_negative_string = FromString("-0");
    EXPECT_TRUE(zero_int == zero_negative_string);
}

TEST(ConversionCompatibility, ZeroPlusString) {
    Int2025T zero_int = FromInt(0);
    Int2025T zero_with_plus = FromString("+0");
    EXPECT_TRUE(zero_int == zero_with_plus);
}

TEST(ConversionCompatibility, ZeroStringVariants) {
    Int2025T zero_string = FromString("0");
    Int2025T zero_negative_string = FromString("-0");
    Int2025T zero_with_plus = FromString("+0");

    EXPECT_TRUE(zero_string == zero_negative_string);
    EXPECT_TRUE(zero_string == zero_with_plus);
}
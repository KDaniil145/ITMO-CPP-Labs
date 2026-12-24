#include <gtest/gtest.h>
#include "lib/number.h"

TEST(IntegerLimits, MaxValue) {
    Int2025T max_int = FromInt(2147483647);
    EXPECT_TRUE(max_int == FromInt(2147483647));
}

TEST(IntegerLimits, MinValue) {
    Int2025T min_int = FromInt(-2147483648);
    EXPECT_TRUE(min_int == FromInt(-2147483648));
}

TEST(IntegerLimits, ArithmeticWithMAX) {
    Int2025T max_int = FromInt(2147483647);
    Int2025T zero = FromInt(0);
    Int2025T result = max_int + zero;
    EXPECT_TRUE(result == max_int);
}

TEST(IntegerLimits, ArithmeticWithMIN) {
    Int2025T min_int = FromInt(-2147483648);
    Int2025T zero = FromInt(0);
    Int2025T result = min_int + zero;
    EXPECT_TRUE(result == min_int);
}

TEST(PowersOfTwo, Power8) {
    Int2025T power_8 = FromInt(256);
    Int2025T expected_8 = FromString("256");
    EXPECT_TRUE(power_8 == expected_8);
}

TEST(PowersOfTwo, Power16) {
    Int2025T power_16 = FromString("65536");
    Int2025T expected_16 = FromString("65536");
    EXPECT_TRUE(power_16 == expected_16);
}

TEST(PowersOfTwo, Power32) {
    Int2025T power_32 = FromString("4294967296");
    Int2025T expected_32 = FromString("4294967296");
    EXPECT_TRUE(power_32 == expected_32);
}

TEST(PowersOfTen, Power10) {
    Int2025T power_10 = FromString("10000000000");
    Int2025T expected_10 = FromString("10000000000");
    EXPECT_TRUE(power_10 == expected_10);
}

TEST(PowersOfTen, Power20) {
    Int2025T power_20 = FromString("100000000000000000000");
    Int2025T expected_20 = FromString("100000000000000000000");
    EXPECT_TRUE(power_20 == expected_20);
}

TEST(PowersOfTen, Power50) {
    Int2025T power_50 = FromString("100000000000000000000000000000000000000000000000000");
    Int2025T expected_50 = FromString("100000000000000000000000000000000000000000000000000");
    EXPECT_TRUE(power_50 == expected_50);
}

TEST(SingleDigit, Zero) {
    Int2025T num = FromInt(0);
    Int2025T expected = FromInt(0);
    EXPECT_TRUE(num == expected);
}

TEST(SingleDigit, One) {
    Int2025T num = FromInt(1);
    Int2025T expected = FromInt(1);
    EXPECT_TRUE(num == expected);
}

TEST(SingleDigit, Five) {
    Int2025T num = FromInt(5);
    Int2025T expected = FromInt(5);
    EXPECT_TRUE(num == expected);
}

TEST(SingleDigit, Nine) {
    Int2025T num = FromInt(9);
    Int2025T expected = FromInt(9);
    EXPECT_TRUE(num == expected);
}

TEST(AlternatingSign, AdditionOpposites) {
    Int2025T a = FromInt(100);
    Int2025T b = FromInt(-100);
    Int2025T sum = a + b;
    Int2025T zero = FromInt(0);
    EXPECT_TRUE(sum == zero);
}

TEST(AlternatingSign, MultiplicationOpposites) {
    Int2025T a = FromInt(100);
    Int2025T b = FromInt(-100);
    Int2025T product = a * b;
    Int2025T expected_negative = FromInt(-10000);
    EXPECT_TRUE(product == expected_negative);
}

TEST(RepeatedOperations, PowerOf2Through10Multiplications) {
    Int2025T result = FromInt(1);
    Int2025T two = FromInt(2);

    for(int i = 0; i < 10; ++i) {
        result = result * two;
    }

    Int2025T expected = FromInt(1024);
    EXPECT_TRUE(result == expected);
}

TEST(ZeroOperations, DivisionZeroByNumber) {
    Int2025T zero = FromInt(0);
    Int2025T any_num = FromInt(12345);
    Int2025T div_result = zero / any_num;
    EXPECT_TRUE(div_result == zero);
}

TEST(ZeroOperations, MultiplicationZeroByNumber) {
    Int2025T zero = FromInt(0);
    Int2025T any_num = FromInt(12345);
    Int2025T mult_result = zero * any_num;
    EXPECT_TRUE(mult_result == zero);
}

TEST(StringSpecialCases, AllOnesPattern) {
    Int2025T all_ones = FromString("11111111111111111111");
    Int2025T expected_ones = FromString("11111111111111111111");
    EXPECT_TRUE(all_ones == expected_ones);
}

TEST(StringSpecialCases, AlternatingPattern) {
    Int2025T alternating = FromString("12121212121212121212");
    Int2025T expected_alt = FromString("12121212121212121212");
    EXPECT_TRUE(alternating == expected_alt);
}

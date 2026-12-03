#include <gtest/gtest.h>
#include "TimeParser.h"

// Test suite: TimeParserTest
TEST(TimeParserTest, TestCaseCorrectTime)
{

    // Test with correct time string
    ASSERT_EQ(time_parse("142010"), 1210);
}

TEST(TimeParserTest, TestCaseHoursBoundary)
{
    ASSERT_EQ(time_parse("230001"), 1);
    ASSERT_EQ(time_parse("240001"), TIME_OUT_OF_BOUNDARY_ERROR);
}
TEST(TimeParserTest, TestCaseMinutesBoundary)
{
    ASSERT_EQ(time_parse("235901"), 59 * 60 + 1);
    ASSERT_EQ(time_parse("236001"), TIME_OUT_OF_BOUNDARY_ERROR);
}
TEST(TimeParserTest, TestCaseSecondsBoundary)
{
    ASSERT_EQ(time_parse("000059"), 59);
    ASSERT_EQ(time_parse("000060"), TIME_OUT_OF_BOUNDARY_ERROR);
}
TEST(TimeParserTest, TestCaseZeroSeconds)
{
    ASSERT_EQ(time_parse("000001"), 1);
    ASSERT_EQ(time_parse("000000"), TIME_WAS_ZERO_ERROR);
}
TEST(TimeParserTest, TestCaseArrayLen)
{

    ASSERT_EQ(time_parse("000001"), 1);
    ASSERT_EQ(time_parse("00001"), TIME_LEN_ERROR);

    // Jos halutaan että merkkijonon pitää olla \0 terminoitu niin alla oleva rivi tarkistaa sen.
    // ASSERT_EQ(time_parse("0000010"), TIME_LEN_ERROR);
}
TEST(TimeParserTest, TestCaseNotNumber)
{

    ASSERT_EQ(time_parse("000001"), 1);
    ASSERT_EQ(time_parse("00a201"), TIME_NOT_NUMBER_ERROR);
    ASSERT_EQ(time_parse("0-0010"), TIME_NOT_NUMBER_ERROR);
}

TEST(TimeParserTest, TestCaseErrToMsg)
{
    ASSERT_STREQ(time_err_to_msg(TIME_LEN_ERROR), "TIME_LEN_ERROR");
    ASSERT_STREQ(time_err_to_msg(TIME_NOT_NUMBER_ERROR), "TIME_NOT_NUMBER_ERROR");
    ASSERT_STREQ(time_err_to_msg(TIME_ARRAY_ERROR), "TIME_ARRAY_ERROR");
    ASSERT_STREQ(time_err_to_msg(TIME_VALUE_ERROR), "TIME_VALUE_ERROR");
    ASSERT_STREQ(time_err_to_msg(TIME_OUT_OF_BOUNDARY_ERROR), "TIME_OUT_OF_BOUNDARY_ERROR");
    ASSERT_STREQ(time_err_to_msg(TIME_WAS_ZERO_ERROR), "TIME_WAS_ZERO_ERROR");
    ASSERT_STREQ(time_err_to_msg(-67), "Unknown time error");
}

// https://google.github.io/googletest/reference/testing.html
// https://google.github.io/googletest/reference/assertions.html

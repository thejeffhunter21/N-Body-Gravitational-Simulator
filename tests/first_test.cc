#include <gtest/gtest.h>
#include <math_utils.h>

TEST(first_test, BasicAssertions) {
	EXPECT_EQ(add(2, 2), 4);
}
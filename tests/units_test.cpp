#include <gtest/gtest.h>

#include "units.h"

// Checks the constant against the CODATA 2018 value it was taken from.
// Tolerance is the standard uncertainty, 0.00015e-11 m^3 kg^-1 s^-2.
TEST(UnitsTest, GravitationalConstantMatchesCODATA) {
    constexpr double cited = 6.67430e-11;
    constexpr double sigma = 0.00015e-11;
    EXPECT_NEAR(nbody::units::G, cited, sigma);
}

// G is a positive quantity. A sign error in the header would fail this.
TEST(UnitsTest, GravitationalConstantIsPositive) {
    EXPECT_GT(nbody::units::G, 0.0);
}
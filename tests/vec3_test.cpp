#include <gtest/gtest.h>
#include <cmath>
#include <limits>

#include "vec3.h"

using nbody::vec3::vec3;
using nbody::vec3::add;
using nbody::vec3::subtract;
using nbody::vec3::scalar;
using nbody::vec3::dot;
using nbody::vec3::magnitude;
// Note: sqrt is NOT imported; use nbody::vec3::sqrt to avoid ambiguity with std::sqrt

// ============================================================================
// ADD TESTS - Hand-computed expected values
// ============================================================================
TEST(Vec3Test, DefaultConstructedIsZero) {
    vec3 v;
    EXPECT_DOUBLE_EQ(v.x, 0.0);
    EXPECT_DOUBLE_EQ(v.y, 0.0);
    EXPECT_DOUBLE_EQ(v.z, 0.0);
}

TEST(Vec3Test, AddIsComponentwise) {
    vec3 a{1.0, 2.0, 3.0};
    vec3 b{4.0, -5.0, 6.5};
    vec3 r = add(a, b);
    EXPECT_DOUBLE_EQ(r.x, 5.0);
    EXPECT_DOUBLE_EQ(r.y, -3.0);
    EXPECT_DOUBLE_EQ(r.z, 9.5);
}

TEST(Vec3Test, AddIsCommutative) {
    vec3 a{1.5, -2.0, 0.25};
    vec3 b{-7.0, 3.0, 8.0};
    vec3 ab = add(a, b);
    vec3 ba = add(b, a);
    EXPECT_DOUBLE_EQ(ab.x, ba.x);
    EXPECT_DOUBLE_EQ(ab.y, ba.y);
    EXPECT_DOUBLE_EQ(ab.z, ba.z);
}

TEST(Vec3Test, AddZeroIsIdentity) {
    vec3 a{3.0, -1.0, 2.0};
    vec3 r = add(a, vec3{});
    EXPECT_DOUBLE_EQ(r.x, a.x);
    EXPECT_DOUBLE_EQ(r.y, a.y);
    EXPECT_DOUBLE_EQ(r.z, a.z);
}

TEST(Vec3Test, AddDoesNotModifyInputs) {
    vec3 a{1.0, 2.0, 3.0};
    vec3 b{4.0, 5.0, 6.0};
    (void)add(a, b);
    EXPECT_DOUBLE_EQ(a.x, 1.0);
    EXPECT_DOUBLE_EQ(a.y, 2.0);
    EXPECT_DOUBLE_EQ(a.z, 3.0);
    EXPECT_DOUBLE_EQ(b.x, 4.0);
    EXPECT_DOUBLE_EQ(b.y, 5.0);
    EXPECT_DOUBLE_EQ(b.z, 6.0);
}

// ============================================================================
// SUBTRACT TESTS - Hand-computed expected values
// ============================================================================
TEST(Vec3Test, SubtractIsComponentwise) {
    vec3 a{5.0, 3.0, 8.0};
    vec3 b{2.0, 1.0, 3.0};
    vec3 r = subtract(a, b);
    // Expected: (5-2, 3-1, 8-3) = (3, 2, 5)
    EXPECT_DOUBLE_EQ(r.x, 3.0);
    EXPECT_DOUBLE_EQ(r.y, 2.0);
    EXPECT_DOUBLE_EQ(r.z, 5.0);
}

TEST(Vec3Test, SubtractWithNegatives) {
    vec3 a{-1.0, 2.0, -3.0};
    vec3 b{1.0, -2.0, 3.0};
    vec3 r = subtract(a, b);
    // Expected: (-1-1, 2-(-2), -3-3) = (-2, 4, -6)
    EXPECT_DOUBLE_EQ(r.x, -2.0);
    EXPECT_DOUBLE_EQ(r.y, 4.0);
    EXPECT_DOUBLE_EQ(r.z, -6.0);
}

TEST(Vec3Test, SubtractZeroIsIdentity) {
    vec3 a{3.0, -1.0, 2.0};
    vec3 r = subtract(a, vec3{});
    EXPECT_DOUBLE_EQ(r.x, a.x);
    EXPECT_DOUBLE_EQ(r.y, a.y);
    EXPECT_DOUBLE_EQ(r.z, a.z);
}

TEST(Vec3Test, SubtractSelfIsZero) {
    vec3 a{3.5, -2.1, 7.9};
    vec3 r = subtract(a, a);
    EXPECT_DOUBLE_EQ(r.x, 0.0);
    EXPECT_DOUBLE_EQ(r.y, 0.0);
    EXPECT_DOUBLE_EQ(r.z, 0.0);
}

// ============================================================================
// SCALAR TESTS - Hand-computed expected values
// ============================================================================
TEST(Vec3Test, ScalarMultiplicationByTwo) {
    vec3 a{1.0, 2.0, 3.0};
    vec3 r = scalar(a, 2.0);
    // Expected: (2*1, 2*2, 2*3) = (2, 4, 6)
    EXPECT_DOUBLE_EQ(r.x, 2.0);
    EXPECT_DOUBLE_EQ(r.y, 4.0);
    EXPECT_DOUBLE_EQ(r.z, 6.0);
}

TEST(Vec3Test, ScalarMultiplicationByNegative) {
    vec3 a{1.0, -2.0, 3.0};
    vec3 r = scalar(a, -1.5);
    // Expected: (-1.5*1, -1.5*(-2), -1.5*3) = (-1.5, 3, -4.5)
    EXPECT_DOUBLE_EQ(r.x, -1.5);
    EXPECT_DOUBLE_EQ(r.y, 3.0);
    EXPECT_DOUBLE_EQ(r.z, -4.5);
}

TEST(Vec3Test, ScalarMultiplicationByZero) {
    vec3 a{5.0, -3.0, 7.0};
    vec3 r = scalar(a, 0.0);
    EXPECT_DOUBLE_EQ(r.x, 0.0);
    EXPECT_DOUBLE_EQ(r.y, 0.0);
    EXPECT_DOUBLE_EQ(r.z, 0.0);
}

TEST(Vec3Test, ScalarMultiplicationByOne) {
    vec3 a{3.5, -1.2, 7.8};
    vec3 r = scalar(a, 1.0);
    EXPECT_DOUBLE_EQ(r.x, a.x);
    EXPECT_DOUBLE_EQ(r.y, a.y);
    EXPECT_DOUBLE_EQ(r.z, a.z);
}

TEST(Vec3Test, ScalarMultiplicationByFraction) {
    vec3 a{4.0, 6.0, 8.0};
    vec3 r = scalar(a, 0.5);
    // Expected: (0.5*4, 0.5*6, 0.5*8) = (2, 3, 4)
    EXPECT_DOUBLE_EQ(r.x, 2.0);
    EXPECT_DOUBLE_EQ(r.y, 3.0);
    EXPECT_DOUBLE_EQ(r.z, 4.0);
}

// ============================================================================
// DOT PRODUCT TESTS - Hand-computed expected values
// ============================================================================
TEST(Vec3Test, DotProductBasic) {
    vec3 a{1.0, 2.0, 3.0};
    vec3 b{4.0, 5.0, 6.0};
    double r = dot(a, b);
    // Expected: 1*4 + 2*5 + 3*6 = 4 + 10 + 18 = 32
    EXPECT_DOUBLE_EQ(r, 32.0);
}

TEST(Vec3Test, DotProductWithNegatives) {
    vec3 a{-1.0, 2.0, 3.0};
    vec3 b{4.0, -5.0, 6.0};
    double r = dot(a, b);
    // Expected: (-1)*4 + 2*(-5) + 3*6 = -4 - 10 + 18 = 4
    EXPECT_DOUBLE_EQ(r, 4.0);
}

TEST(Vec3Test, DotProductOrthogonal) {
    vec3 a{1.0, 0.0, 0.0};
    vec3 b{0.0, 1.0, 0.0};
    double r = dot(a, b);
    // Expected: 1*0 + 0*1 + 0*0 = 0 (orthogonal vectors)
    EXPECT_DOUBLE_EQ(r, 0.0);
}

TEST(Vec3Test, DotProductWithZero) {
    vec3 a{5.0, -3.0, 7.0};
    vec3 b{0.0, 0.0, 0.0};
    double r = dot(a, b);
    EXPECT_DOUBLE_EQ(r, 0.0);
}

TEST(Vec3Test, DotProductCommutativity) {
    vec3 a{2.5, -1.3, 4.7};
    vec3 b{-0.5, 3.2, 1.1};
    double ab = dot(a, b);
    double ba = dot(b, a);
    EXPECT_DOUBLE_EQ(ab, ba);
}

// ============================================================================
// MAGNITUDE TESTS - Hand-computed expected values
// ============================================================================
TEST(Vec3Test, MagnitudeBasic) {
    vec3 a{3.0, 4.0, 0.0};
    double r = magnitude(a);
    // Expected: sqrt(3^2 + 4^2 + 0^2) = sqrt(9 + 16) = sqrt(25) = 5.0
    EXPECT_DOUBLE_EQ(r, 5.0);
}

TEST(Vec3Test, MagnitudeUnitVectors) {
    vec3 a{1.0, 1.0, 1.0};
    double r = magnitude(a);
    // Expected: sqrt(1 + 1 + 1) = sqrt(3) ≈ 1.732...
    EXPECT_DOUBLE_EQ(r, std::sqrt(3.0));
}

TEST(Vec3Test, MagnitudeZero) {
    vec3 a{0.0, 0.0, 0.0};
    double r = magnitude(a);
    EXPECT_DOUBLE_EQ(r, 0.0);
}

TEST(Vec3Test, MagnitudeNegativeComponents) {
    vec3 a{-3.0, -4.0, 0.0};
    double r = magnitude(a);
    // Expected: sqrt((-3)^2 + (-4)^2 + 0^2) = sqrt(9 + 16) = 5.0
    EXPECT_DOUBLE_EQ(r, 5.0);
}

TEST(Vec3Test, MagnitudeComplex) {
    vec3 a{1.0, 2.0, 2.0};
    double r = magnitude(a);
    // Expected: sqrt(1 + 4 + 4) = sqrt(9) = 3.0
    EXPECT_DOUBLE_EQ(r, 3.0);
}

// ============================================================================
// SQRT TESTS - Newton's method vs std::sqrt
// ============================================================================

// Helper to compute relative error
double relativeError(double computed, double expected) {
    if (expected == 0.0) {
        return computed == 0.0 ? 0.0 : std::numeric_limits<double>::infinity();
    }
    return std::abs(computed - expected) / std::abs(expected);
}

TEST(SqrtTest, SqrtMatchesStdSqrt_Zero) {
    double result = nbody::vec3::sqrt(0.0);
    double expected = std::sqrt(0.0);
    EXPECT_DOUBLE_EQ(result, expected);
}

TEST(SqrtTest, SqrtMatchesStdSqrt_One) {
    double result = sqrt(1.0);
    double expected = std::sqrt(1.0);
    EXPECT_DOUBLE_EQ(result, expected);
}

TEST(SqrtTest, SqrtMatchesStdSqrt_Perfect) {
    double inputs[] = {4.0, 9.0, 16.0, 25.0, 100.0};
    for (double x : inputs) {
        double result = sqrt(x);
        double expected = std::sqrt(x);
        double rel_err = relativeError(result, expected);
        EXPECT_LE(rel_err, 1e-15) << "x=" << x << ", computed=" << result
                                   << ", expected=" << expected;
    }
}

TEST(SqrtTest, SqrtMatchesStdSqrt_NonPerfect) {
    double inputs[] = {2.0, 3.0, 5.0, 7.0, 11.0, 13.0, 15.0};
    for (double x : inputs) {
        double result = sqrt(x);
        double expected = std::sqrt(x);
        double rel_err = relativeError(result, expected);
        EXPECT_LE(rel_err, 1e-15) << "x=" << x << ", computed=" << result
                                   << ", expected=" << expected;
    }
}

TEST(SqrtTest, SqrtMatchesStdSqrt_VerySmall) {
    double inputs[] = {1e-10, 1e-20, 1e-50, 1e-100, 1e-200, 1e-308};
    for (double x : inputs) {
        double result = sqrt(x);
        double expected = std::sqrt(x);
        double rel_err = relativeError(result, expected);
        EXPECT_LE(rel_err, 1e-13) << "x=" << x << ", computed=" << result
                                   << ", expected=" << expected;
    }
}

TEST(SqrtTest, SqrtMatchesStdSqrt_VeryLarge) {
    double inputs[] = {1e10, 1e20, 1e50, 1e100, 1e200, 1e308};
    for (double x : inputs) {
        double result = sqrt(x);
        double expected = std::sqrt(x);
        double rel_err = relativeError(result, expected);
        EXPECT_LE(rel_err, 1e-13) << "x=" << x << ", computed=" << result
                                   << ", expected=" << expected;
    }
}

TEST(SqrtTest, SqrtMatchesStdSqrt_Sweep) {
    // Test a range of regular values
    for (double x = 0.1; x <= 1000.0; x *= 1.5) {
        double result = sqrt(x);
        double expected = std::sqrt(x);
        double rel_err = relativeError(result, expected);
        EXPECT_LE(rel_err, 1e-15) << "x=" << x;
    }
}

// ============================================================================
// SQRT EDGE CASES
// ============================================================================

TEST(SqrtTest, EdgeCase_NegativeInput) {
    double result = sqrt(-1.0);
    EXPECT_TRUE(std::isnan(result)) << "Negative input should return NaN";
}

TEST(SqrtTest, EdgeCase_NegativeInputVarious) {
    double inputs[] = {-0.1, -1.0, -1e10, -1e100};
    for (double x : inputs) {
        double result = sqrt(x);
        EXPECT_TRUE(std::isnan(result)) << "x=" << x << " should return NaN";
    }
}

TEST(SqrtTest, EdgeCase_NaNInput) {
    double nan = std::numeric_limits<double>::quiet_NaN();
    double result = sqrt(nan);
    EXPECT_TRUE(std::isnan(result)) << "NaN input should return NaN";
}

TEST(SqrtTest, EdgeCase_PlusInfinity) {
    double inf = std::numeric_limits<double>::infinity();
    double result = sqrt(inf);
    EXPECT_TRUE(std::isinf(result) && result > 0) << "Should return +inf";
}

TEST(SqrtTest, EdgeCase_NegativeZero) {
    double neg_zero = -0.0;
    double result = sqrt(neg_zero);
    // -0.0 should return -0.0
    EXPECT_EQ(result, neg_zero);
    EXPECT_TRUE(std::signbit(result)) << "Should preserve sign of zero";
}

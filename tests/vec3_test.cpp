#include <gtest/gtest.h>

#include "vec3.h"

using nbody::vec3::vec3;
using nbody::vec3::add;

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

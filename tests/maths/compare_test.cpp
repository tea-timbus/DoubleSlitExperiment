#include "dse/maths/compare.hpp"

#include <gtest/gtest.h>

#include <cmath>
#include <limits>
#include <stdexcept>

using dse::maths::nearlyEqual;

namespace {
constexpr double kInf = std::numeric_limits<double>::infinity();
constexpr double kNaN = std::numeric_limits<double>::quiet_NaN();
} // namespace

TEST(NearlyEqual, IdenticalValuesAreEqual) {
    EXPECT_TRUE(nearlyEqual(0.0, 0.0));
    EXPECT_TRUE(nearlyEqual(-3.5, -3.5));
}

TEST(NearlyEqual, RoundingErrorIsIgnored) {
    // 0.1 + 0.2 is stored as 0.30000000000000004, so == would say false.
    EXPECT_FALSE(0.1 + 0.2 == 0.3);
    EXPECT_TRUE(nearlyEqual(0.1 + 0.2, 0.3));
}

TEST(NearlyEqual, ClearlyDifferentValuesAreNotEqual) {
    EXPECT_FALSE(nearlyEqual(1.0, 1.1));
    EXPECT_FALSE(nearlyEqual(1.0, -1.0));
}

TEST(NearlyEqual, AbsoluteToleranceNearZero) {
    // Near zero the allowed difference is exactly the tolerance (scale = 1).
    EXPECT_TRUE(nearlyEqual(0.0, 1e-12));  // on the boundary
    EXPECT_FALSE(nearlyEqual(0.0, 2e-12)); // just past it
}

TEST(NearlyEqual, RelativeToleranceForLargeValues) {
    // At 1e20 the allowed difference grows to 1e-12 * 1e20 = 1e8.
    EXPECT_TRUE(nearlyEqual(1e20, 1e20 + 1e7));
    EXPECT_FALSE(nearlyEqual(1e20, 1e20 + 1e9));
}

TEST(NearlyEqual, CustomTolerance) {
    EXPECT_TRUE(nearlyEqual(1.0, 1.05, 0.1));
    EXPECT_FALSE(nearlyEqual(1.0, 1.2, 0.1));
}

TEST(NearlyEqual, ZeroToleranceMeansExactlyEqual) {
    EXPECT_TRUE(nearlyEqual(1.0, 1.0, 0.0));
    EXPECT_FALSE(nearlyEqual(1.0, std::nextafter(1.0, 2.0), 0.0));
}

TEST(NearlyEqual, NaNIsNeverEqual) {
    EXPECT_FALSE(nearlyEqual(kNaN, kNaN));
    EXPECT_FALSE(nearlyEqual(kNaN, 1.0));
    EXPECT_FALSE(nearlyEqual(1.0, kNaN));
}

TEST(NearlyEqual, Infinities) {
    EXPECT_TRUE(nearlyEqual(kInf, kInf));
    EXPECT_TRUE(nearlyEqual(-kInf, -kInf));
    EXPECT_FALSE(nearlyEqual(kInf, -kInf));
    EXPECT_FALSE(nearlyEqual(kInf, 1e308));
    EXPECT_FALSE(nearlyEqual(-1e308, -kInf));
}

TEST(NearlyEqual, HugeOppositeValuesDoNotOverflowIntoTrue) {
    // 1e308 - (-1e308) overflows to infinity; the answer must still be false.
    EXPECT_FALSE(nearlyEqual(1e308, -1e308));
}

TEST(NearlyEqual, InvalidToleranceThrows) {
    EXPECT_THROW((void)nearlyEqual(1.0, 1.0, -1e-12), std::invalid_argument);
    EXPECT_THROW((void)nearlyEqual(1.0, 1.0, kNaN), std::invalid_argument);
    EXPECT_THROW((void)nearlyEqual(1.0, 1.0, kInf), std::invalid_argument);
}


#include <gtest/gtest.h>

#include "market_data.hpp"

#include <limits>
#include <stdexcept>
#include <vector>

using yubi::YieldCurve;
using yubi::YieldCurvePoint;

TEST(YieldCurveTest, InterpolatesBetweenTwoPoints) {
    YieldCurve curve({
        {1.0, 0.04},
        {3.0, 0.06}
    });

    EXPECT_NEAR(curve.zero_rate_at(2.0), 0.05, 1e-12);
}

TEST(YieldCurveTest, ReturnsExactRateAtCurvePoint) {
    YieldCurve curve({
        {1.0, 0.04},
        {3.0, 0.06}
    });

    EXPECT_NEAR(curve.zero_rate_at(3.0), 0.06, 1e-12);
}

TEST(YieldCurveTest, UsesFlatExtrapolationBeforeFirstPoint) {
    YieldCurve curve({
        {1.0, 0.04},
        {3.0, 0.06}
    });

    EXPECT_NEAR(curve.zero_rate_at(0.5), 0.04, 1e-12);
}

TEST(YieldCurveTest, UsesFlatExtrapolationAfterLastPoint) {
    YieldCurve curve({
        {1.0, 0.04},
        {3.0, 0.06}
    });

    EXPECT_NEAR(curve.zero_rate_at(5.0), 0.06, 1e-12);
}

TEST(YieldCurveTest, SupportsSinglePointCurve) {
    YieldCurve curve({
        {2.0, 0.05}
    });

    EXPECT_NEAR(curve.zero_rate_at(1.0), 0.05, 1e-12);
    EXPECT_NEAR(curve.zero_rate_at(4.0), 0.05, 1e-12);
}

TEST(YieldCurveTest, RejectsEmptyCurve) {
    EXPECT_THROW(
        YieldCurve({}),
        std::invalid_argument
    );
}

TEST(YieldCurveTest, RejectsNonPositiveTenor) {
    EXPECT_THROW(
        YieldCurve({{0.0, 0.05}}),
        std::invalid_argument
    );

    EXPECT_THROW(
        YieldCurve({{-1.0, 0.05}}),
        std::invalid_argument
    );
}

TEST(YieldCurveTest, RejectsNonFiniteTenor) {
    EXPECT_THROW(
        YieldCurve({
            {std::numeric_limits<double>::infinity(), 0.05}
        }),
        std::invalid_argument
    );
}

TEST(YieldCurveTest, RejectsInvalidZeroRate) {
    EXPECT_THROW(
        YieldCurve({{1.0, -1.0}}),
        std::invalid_argument
    );

    EXPECT_THROW(
        YieldCurve({
            {1.0, std::numeric_limits<double>::quiet_NaN()}
        }),
        std::invalid_argument
    );
}

TEST(YieldCurveTest, RejectsUnorderedOrDuplicateTenors) {
    EXPECT_THROW(
        YieldCurve({
            {1.0, 0.04},
            {1.0, 0.05}
        }),
        std::invalid_argument
    );

    EXPECT_THROW(
        YieldCurve({
            {3.0, 0.06},
            {1.0, 0.04}
        }),
        std::invalid_argument
    );
}

TEST(YieldCurveTest, RejectsInvalidRequestedTenor) {
    YieldCurve curve({
        {1.0, 0.04},
        {3.0, 0.06}
    });

    EXPECT_THROW(curve.zero_rate_at(0.0), std::invalid_argument);

    EXPECT_THROW(
        curve.zero_rate_at(
            std::numeric_limits<double>::quiet_NaN()
        ),
        std::invalid_argument
    );
}

TEST(YieldCurveTest, ExposesOriginalCurvePoints) {
    YieldCurve curve({
        {1.0, 0.04},
        {3.0, 0.06}
    });

    ASSERT_EQ(curve.points().size(), 2);
    EXPECT_DOUBLE_EQ(curve.points()[0].tenor_years, 1.0);
    EXPECT_DOUBLE_EQ(curve.points()[1].zero_rate, 0.06);
}

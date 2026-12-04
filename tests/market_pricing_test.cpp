
#include <gtest/gtest.h>

#include "bond.hpp"
#include "market_data.hpp"
#include "pricing_engine.hpp"

#include <cmath>
#include <stdexcept>

using namespace yubi;

TEST(MarketPricingTest, PricesBondUsingDifferentZeroRates) {
    Bond bond(
        1000.0,
        0.08,
        "2026-01-01",
        "2028-01-01",
        PaymentFrequency::Annual,
        DayCountConvention::Actual365Fixed
    );

    MarketDataSnapshot market_data{
        "2026-01-01",
        YieldCurve({
            {1.0, 0.04},
            {2.0, 0.06}
        })
    };

    const double actual =
        PricingEngine::calculate_price(bond, market_data);

    const double expected =
        80.0 / std::pow(1.04, 1.0) +
        1080.0 / std::pow(1.06, 2.0);

    EXPECT_NEAR(actual, expected, 1e-9);
}

TEST(MarketPricingTest, ExcludesAlreadyPaidCashFlows) {
    Bond bond(
        1000.0,
        0.08,
        "2026-01-01",
        "2028-01-01",
        PaymentFrequency::Annual,
        DayCountConvention::Actual365Fixed
    );

    MarketDataSnapshot market_data{
        "2027-01-01",
        YieldCurve({
            {1.0, 0.04},
            {2.0, 0.06}
        })
    };

    const double actual =
        PricingEngine::calculate_price(bond, market_data);

    const double expected = 1080.0 / 1.04;

    EXPECT_NEAR(actual, expected, 1e-9);
}

TEST(MarketPricingTest, RejectsValuationDateBeforeIssueDate) {
    Bond bond(
        1000.0,
        0.08,
        "2026-01-01",
        "2028-01-01",
        PaymentFrequency::Annual,
        DayCountConvention::Actual365Fixed
    );

    MarketDataSnapshot market_data{
        "2025-12-31",
        YieldCurve({
            {1.0, 0.04},
            {2.0, 0.06}
        })
    };

    EXPECT_THROW(
        PricingEngine::calculate_price(bond, market_data),
        std::invalid_argument
    );
}

TEST(MarketPricingTest, RejectsInvalidValuationDate) {
    Bond bond(
        1000.0,
        0.08,
        "2026-01-01",
        "2028-01-01",
        PaymentFrequency::Annual,
        DayCountConvention::Actual365Fixed
    );

    MarketDataSnapshot market_data{
        "2027-02-30",
        YieldCurve({
            {1.0, 0.04},
            {2.0, 0.06}
        })
    };

    EXPECT_THROW(
        PricingEngine::calculate_price(bond, market_data),
        std::invalid_argument
    );
}

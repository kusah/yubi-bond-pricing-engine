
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


TEST(MarketPricingTest, CalculatesAccruedInterestBetweenCouponDates) {
    Bond bond(
        1000.0, 0.08,
        "2026-01-01", "2028-01-01",
        PaymentFrequency::Annual,
        DayCountConvention::Actual365Fixed
    );

    MarketDataSnapshot market_data{
        "2026-07-02",
        YieldCurve({{1.0, 0.04}})
    };

    const PriceResult result =
        PricingEngine::calculate_clean_dirty_price(
            bond, market_data, "2026-07-02"
        );

    const double expected_accrued = 1000.0 * 0.08 * 182.0 / 365.0;

    EXPECT_NEAR(result.accrued_interest, expected_accrued, 1e-9);
    EXPECT_NEAR(
        result.dirty_price,
        PricingEngine::calculate_price(bond, market_data),
        1e-9
    );
    EXPECT_NEAR(
        result.clean_price,
        result.dirty_price - result.accrued_interest,
        1e-9
    );
}

TEST(MarketPricingTest, AccruedInterestIsZeroOnCouponDate) {
    Bond bond(
        1000.0, 0.08,
        "2026-01-01", "2028-01-01",
        PaymentFrequency::Annual,
        DayCountConvention::Actual365Fixed
    );

    MarketDataSnapshot market_data{
        "2027-01-01",
        YieldCurve({{1.0, 0.04}})
    };

    const PriceResult result =
        PricingEngine::calculate_clean_dirty_price(
            bond, market_data, "2027-01-01"
        );

    EXPECT_DOUBLE_EQ(result.accrued_interest, 0.0);
    EXPECT_DOUBLE_EQ(result.clean_price, result.dirty_price);
}

TEST(MarketPricingTest, AccruedInterestIsZeroOnIssueDate) {
    Bond bond(
        1000.0, 0.08,
        "2026-01-01", "2028-01-01",
        PaymentFrequency::Annual,
        DayCountConvention::Actual365Fixed
    );

    MarketDataSnapshot market_data{
        "2026-01-01",
        YieldCurve({{1.0, 0.04}})
    };

    const PriceResult result =
        PricingEngine::calculate_clean_dirty_price(
            bond, market_data, "2026-01-01"
        );

    EXPECT_DOUBLE_EQ(result.accrued_interest, 0.0);
}

TEST(MarketPricingTest, CalculatesActual360AccruedInterest) {
    Bond bond(
        1000.0, 0.08,
        "2026-01-01", "2028-01-01",
        PaymentFrequency::Annual,
        DayCountConvention::Actual360
    );

    MarketDataSnapshot market_data{
        "2026-07-02",
        YieldCurve({{1.0, 0.04}})
    };

    const PriceResult result =
        PricingEngine::calculate_clean_dirty_price(
            bond, market_data, "2026-07-02"
        );

    const double expected = 1000.0 * 0.08 * 182.0 / 360.0;

    EXPECT_NEAR(result.accrued_interest, expected, 1e-9);
}

TEST(MarketPricingTest, RejectsSettlementDateDifferentFromValuationDate) {
    Bond bond(
        1000.0, 0.08,
        "2026-01-01", "2028-01-01",
        PaymentFrequency::Annual,
        DayCountConvention::Actual365Fixed
    );

    MarketDataSnapshot market_data{
        "2026-07-02",
        YieldCurve({{1.0, 0.04}})
    };

    EXPECT_THROW(
        PricingEngine::calculate_clean_dirty_price(
            bond, market_data, "2026-07-03"
        ),
        std::invalid_argument
    );
}

TEST(MarketPricingTest, RejectsSettlementOnOrAfterMaturity) {
    Bond bond(
        1000.0, 0.08,
        "2026-01-01", "2028-01-01",
        PaymentFrequency::Annual,
        DayCountConvention::Actual365Fixed
    );

    MarketDataSnapshot maturity_data{
        "2028-01-01",
        YieldCurve({{1.0, 0.04}})
    };

    EXPECT_THROW(
        PricingEngine::calculate_clean_dirty_price(
            bond, maturity_data, "2028-01-01"
        ),
        std::invalid_argument
    );

    MarketDataSnapshot post_maturity_data{
        "2028-01-02",
        YieldCurve({{1.0, 0.04}})
    };

    EXPECT_THROW(
        PricingEngine::calculate_clean_dirty_price(
            bond, post_maturity_data, "2028-01-02"
        ),
        std::invalid_argument
    );
}

TEST(MarketPricingTest, CalculatesAccruedInterestOneDayBeforeCoupon) {
    Bond bond(
        1000.0, 0.08,
        "2026-01-01", "2028-01-01",
        PaymentFrequency::Annual,
        DayCountConvention::Actual365Fixed
    );

    MarketDataSnapshot market_data{
        "2026-12-31",
        YieldCurve({{1.0, 0.04}})
    };

    const PriceResult result =
        PricingEngine::calculate_clean_dirty_price(
            bond, market_data, "2026-12-31"
        );

    const double expected = 1000.0 * 0.08 * 364.0 / 365.0;

    EXPECT_NEAR(result.accrued_interest, expected, 1e-9);
    EXPECT_LT(result.accrued_interest, 80.0);
}
TEST(MarketPricingTest, RejectsInvalidSettlementDate) {
    Bond bond(
        1000.0, 0.08,
        "2026-01-01", "2028-01-01",
        PaymentFrequency::Annual,
        DayCountConvention::Actual365Fixed
    );

    MarketDataSnapshot market_data{
        "2026-13-01",
        YieldCurve({{1.0, 0.04}})
    };

    EXPECT_THROW(
        PricingEngine::calculate_clean_dirty_price(
            bond, market_data, "2026-13-01"
        ),
        std::invalid_argument
    );
}

TEST(MarketPricingTest, RejectsSettlementBeforeIssueDate) {
    Bond bond(
        1000.0, 0.08,
        "2026-01-01", "2028-01-01",
        PaymentFrequency::Annual,
        DayCountConvention::Actual365Fixed
    );

    MarketDataSnapshot market_data{
        "2025-12-31",
        YieldCurve({{1.0, 0.04}})
    };

    EXPECT_THROW(
        PricingEngine::calculate_clean_dirty_price(
            bond, market_data, "2025-12-31"
        ),
        std::invalid_argument
    );
}

TEST(MarketPricingTest, RejectsValuationDateOnMaturity) {
    Bond bond(
        1000.0, 0.08,
        "2026-01-01", "2028-01-01",
        PaymentFrequency::Annual,
        DayCountConvention::Actual365Fixed
    );

    MarketDataSnapshot market_data{
        "2028-01-01",
        YieldCurve({{1.0, 0.04}})
    };

    EXPECT_THROW(
        PricingEngine::calculate_price(bond, market_data),
        std::invalid_argument
    );
}

TEST(MarketPricingTest, RejectsValuationDateAfterMaturity) {
    Bond bond(
        1000.0, 0.08,
        "2026-01-01", "2028-01-01",
        PaymentFrequency::Annual,
        DayCountConvention::Actual365Fixed
    );

    MarketDataSnapshot market_data{
        "2028-01-02",
        YieldCurve({{1.0, 0.04}})
    };

    EXPECT_THROW(
        PricingEngine::calculate_price(bond, market_data),
        std::invalid_argument
    );
}

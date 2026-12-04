#include <gtest/gtest.h>
#include <stdexcept>
#include <limits>
#include "bond.hpp"
#include "cashflow.hpp"
#include "pricing_engine.hpp"
#include "day_count.hpp"

TEST(BondTest, AnnualCouponPayment) {
    yubi::Bond bond(
        1000.0, 0.08,
        "2026-01-01", "2031-01-01",
        yubi::PaymentFrequency::Annual,
        yubi::DayCountConvention::Actual365Fixed
    );

    EXPECT_DOUBLE_EQ(bond.coupon_payment(), 80.0);
}

TEST(BondTest, SemiAnnualCouponPayment) {
    yubi::Bond bond(
        1000.0, 0.08,
        "2026-01-01", "2031-01-01",
        yubi::PaymentFrequency::SemiAnnual,
        yubi::DayCountConvention::Actual365Fixed
    );

    EXPECT_DOUBLE_EQ(bond.coupon_payment(), 40.0);
}

TEST(BondTest, QuarterlyCouponPayment) {
    yubi::Bond bond(
        2000.0, 0.10,
        "2026-01-01", "2031-01-01",
        yubi::PaymentFrequency::Quarterly,
        yubi::DayCountConvention::Actual365Fixed
    );

    EXPECT_DOUBLE_EQ(bond.coupon_payment(), 50.0);
}

TEST(BondTest, RejectsInvalidPaymentFrequency) {
    EXPECT_THROW(
        yubi::Bond(
            1000.0, 0.08,
            "2026-01-01", "2031-01-01",
            static_cast<yubi::PaymentFrequency>(3),
            yubi::DayCountConvention::Actual365Fixed
        ),
        std::invalid_argument
    );
}


TEST(BondTest, RejectsNonPositiveFaceValue) {
    EXPECT_THROW(
        yubi::Bond(
            0.0, 0.08, "2026-01-01", "2031-01-01",
            yubi::PaymentFrequency::Annual,
            yubi::DayCountConvention::Actual365Fixed
        ),
        std::invalid_argument
    );

    EXPECT_THROW(
        yubi::Bond(
            -1000.0, 0.08, "2026-01-01", "2031-01-01",
            yubi::PaymentFrequency::Annual,
            yubi::DayCountConvention::Actual365Fixed
        ),
        std::invalid_argument
    );
}

TEST(BondTest, RejectsNonFiniteFaceValue) {
    EXPECT_THROW(
        yubi::Bond(
            std::numeric_limits<double>::quiet_NaN(),
            0.08, "2026-01-01", "2031-01-01",
            yubi::PaymentFrequency::Annual,
            yubi::DayCountConvention::Actual365Fixed
        ),
        std::invalid_argument
    );

    EXPECT_THROW(
        yubi::Bond(
            std::numeric_limits<double>::infinity(),
            0.08, "2026-01-01", "2031-01-01",
            yubi::PaymentFrequency::Annual,
            yubi::DayCountConvention::Actual365Fixed
        ),
        std::invalid_argument
    );
}

TEST(BondTest, RejectsNegativeCouponRate) {
    EXPECT_THROW(
        yubi::Bond(
            1000.0, -0.08, "2026-01-01", "2031-01-01",
            yubi::PaymentFrequency::Annual,
            yubi::DayCountConvention::Actual365Fixed
        ),
        std::invalid_argument
    );
}

TEST(BondTest, RejectsNonFiniteCouponRate) {
    EXPECT_THROW(
        yubi::Bond(
            1000.0, std::numeric_limits<double>::quiet_NaN(),
            "2026-01-01", "2031-01-01",
            yubi::PaymentFrequency::Annual,
            yubi::DayCountConvention::Actual365Fixed
        ),
        std::invalid_argument
    );

    EXPECT_THROW(
        yubi::Bond(
            1000.0, std::numeric_limits<double>::infinity(),
            "2026-01-01", "2031-01-01",
            yubi::PaymentFrequency::Annual,
            yubi::DayCountConvention::Actual365Fixed
        ),
        std::invalid_argument
    );
}

TEST(BondTest, RejectsInvalidDayCountConvention) {
    EXPECT_THROW(
        yubi::Bond(
            1000.0, 0.08, "2026-01-01", "2031-01-01",
            yubi::PaymentFrequency::Annual,
            static_cast<yubi::DayCountConvention>(99)
        ),
        std::invalid_argument
    );
}


TEST(CashFlowTest, GeneratesSemiAnnualSchedule) {
    yubi::Bond bond(
        1000.0,
        0.08,
        "2026-01-01",
        "2028-01-01",
        yubi::PaymentFrequency::SemiAnnual,
        yubi::DayCountConvention::Actual365Fixed
    );

    auto schedule = yubi::generate_cash_flows(bond);

    ASSERT_EQ(schedule.size(), 4);

    EXPECT_EQ(schedule[0].payment_date, "2026-07-01");
    EXPECT_NEAR(
        schedule[0].amount,
        1000.0 * 0.08 * 181.0 / 365.0,
        1e-10
    );

    EXPECT_EQ(schedule[1].payment_date, "2027-01-01");
    EXPECT_NEAR(
        schedule[1].amount,
        1000.0 * 0.08 * 184.0 / 365.0,
        1e-10
    );

    EXPECT_EQ(schedule[2].payment_date, "2027-07-01");
    EXPECT_NEAR(
        schedule[2].amount,
        1000.0 * 0.08 * 181.0 / 365.0,
        1e-10
    );

    EXPECT_EQ(schedule[3].payment_date, "2028-01-01");
    EXPECT_NEAR(
        schedule[3].amount,
        1000.0 + 1000.0 * 0.08 * 184.0 / 365.0,
        1e-10
    );
}

TEST(CashFlowTest, RejectsUnalignedMaturityDate) {
    yubi::Bond bond(
        1000.0,
        0.08,
        "2026-01-01",
        "2027-02-01",
        yubi::PaymentFrequency::SemiAnnual,
        yubi::DayCountConvention::Actual365Fixed
    );

    EXPECT_THROW(
        yubi::generate_cash_flows(bond),
        std::invalid_argument
    );
}

TEST(CashFlowTest, PreservesMonthEndAnchoring) {
    yubi::Bond bond(
        1000.0, 0.06,
        "2026-01-31", "2026-04-30",
        yubi::PaymentFrequency::Monthly,
        yubi::DayCountConvention::Actual365Fixed
    );

    const auto schedule = yubi::generate_cash_flows(bond);

    ASSERT_EQ(schedule.size(), 3);
    EXPECT_EQ(schedule[0].payment_date, "2026-02-28");
    EXPECT_EQ(schedule[1].payment_date, "2026-03-31");
    EXPECT_EQ(schedule[2].payment_date, "2026-04-30");
}

TEST(CashFlowTest, HandlesLeapYearInAnnualSchedule) {
    yubi::Bond bond(
        1000.0, 0.08,
        "2024-02-29", "2028-02-29",
        yubi::PaymentFrequency::Annual,
        yubi::DayCountConvention::Actual365Fixed
    );

    const auto schedule = yubi::generate_cash_flows(bond);

    ASSERT_EQ(schedule.size(), 4);
    EXPECT_EQ(schedule[0].payment_date, "2025-02-28");
    EXPECT_EQ(schedule[1].payment_date, "2026-02-28");
    EXPECT_EQ(schedule[2].payment_date, "2027-02-28");
    EXPECT_EQ(schedule[3].payment_date, "2028-02-29");
}

TEST(PricingTest, CalculatesPriceAtTenPercentYield) {
    yubi::Bond bond(
        1000.0,
        0.08,
        "2026-01-01",
        "2028-01-01",
        yubi::PaymentFrequency::SemiAnnual,
        yubi::DayCountConvention::Actual365Fixed
    );

    double price = yubi::PricingEngine::calculate_price(
        bond,
        0.10,
        yubi::YieldConvention::EffectiveAnnual
    );

    EXPECT_NEAR(price, 968.6780790481, 0.000001);
}

TEST(PricingTest, RejectsInvalidYield) {
    yubi::Bond bond(
        1000.0,
        0.08,
        "2026-01-01",
        "2028-01-01",
        yubi::PaymentFrequency::SemiAnnual,
        yubi::DayCountConvention::Actual365Fixed
    );

    EXPECT_THROW(
        yubi::PricingEngine::calculate_price(
            bond,
            -1.0,
            yubi::YieldConvention::EffectiveAnnual
        ),
        std::invalid_argument
    );
}

TEST(PricingTest, CalculatesPriceWithNominalAnnualYield) {
    yubi::Bond bond(
        1000.0,
        0.08,
        "2026-01-01",
        "2028-01-01",
        yubi::PaymentFrequency::SemiAnnual,
        yubi::DayCountConvention::Actual365Fixed
    );

    double price = yubi::PricingEngine::calculate_price(
        bond,
        0.10,
        yubi::YieldConvention::NominalAnnual
    );

    EXPECT_NEAR(price, 964.5409605902, 0.000001);
}

TEST(PricingTest, RejectsInvalidNominalPeriodicYield) {
    yubi::Bond bond(
        1000.0,
        0.08,
        "2026-01-01",
        "2028-01-01",
        yubi::PaymentFrequency::SemiAnnual,
        yubi::DayCountConvention::Actual365Fixed
    );

    EXPECT_THROW(
        yubi::PricingEngine::calculate_price(
            bond,
            -2.0,
            yubi::YieldConvention::NominalAnnual
        ),
        std::invalid_argument
    );
}

TEST(CashFlowTest, CalculatesCouponUsingActual360) {
    yubi::Bond bond(
        1000.0,
        0.08,
        "2026-01-01",
        "2026-07-01",
        yubi::PaymentFrequency::SemiAnnual,
        yubi::DayCountConvention::Actual360
    );

    auto schedule = yubi::generate_cash_flows(bond);

    ASSERT_EQ(schedule.size(), 1);

    double expected_coupon = 1000.0 * 0.08 * 181.0 / 360.0;

    EXPECT_NEAR(
        schedule[0].amount,
        1000.0 + expected_coupon,
        1e-10
    );
}
TEST(PricingTest, ZeroYieldEqualsTotalCashFlows) {
    yubi::Bond bond(
        1000.0,
        0.08,
        "2026-01-01",
        "2028-01-01",
        yubi::PaymentFrequency::SemiAnnual,
        yubi::DayCountConvention::Actual365Fixed
    );

    double price = yubi::PricingEngine::calculate_price(
        bond,
        0.0,
        yubi::YieldConvention::EffectiveAnnual
    );

    EXPECT_NEAR(price, 1160.0, 1e-8);
}
TEST(PricingTest, BondPriceDecreasesAsYieldIncreases) {
    yubi::Bond bond(
        1000.0,
        0.08,
        "2026-01-01",
        "2028-01-01",
        yubi::PaymentFrequency::SemiAnnual,
        yubi::DayCountConvention::Actual365Fixed
    );

    double price_at_5 = yubi::PricingEngine::calculate_price(
        bond, 0.05, yubi::YieldConvention::EffectiveAnnual
    );

    double price_at_10 = yubi::PricingEngine::calculate_price(
        bond, 0.10, yubi::YieldConvention::EffectiveAnnual
    );

    double price_at_15 = yubi::PricingEngine::calculate_price(
        bond, 0.15, yubi::YieldConvention::EffectiveAnnual
    );

    EXPECT_GT(price_at_5, price_at_10);
    EXPECT_GT(price_at_10, price_at_15);
}

TEST(PricingTest, BondPricesAtParWhenCouponEqualsYield) {
    yubi::Bond bond(
        1000.0,
        0.08,
        "2026-01-01",
        "2027-01-01",
        yubi::PaymentFrequency::Annual,
        yubi::DayCountConvention::Actual365Fixed
    );

    double price = yubi::PricingEngine::calculate_price(
        bond,
        0.08,
        yubi::YieldConvention::EffectiveAnnual
    );

    EXPECT_NEAR(price, 1000.0, 1e-8);
}

TEST(PricingTest, SupportsAllPaymentFrequenciesAtZeroYield) {
    const double face_value = 1000.0;
    const double coupon_rate = 0.08;

    const yubi::PaymentFrequency frequencies[] = {
        yubi::PaymentFrequency::Annual,
        yubi::PaymentFrequency::SemiAnnual,
        yubi::PaymentFrequency::Quarterly,
        yubi::PaymentFrequency::Monthly
    };

    for (const auto frequency : frequencies) {
        yubi::Bond bond(
            face_value,
            coupon_rate,
            "2026-01-01",
            "2027-01-01",
            frequency,
            yubi::DayCountConvention::Actual365Fixed
        );

        const double price = yubi::PricingEngine::calculate_price(
            bond,
            0.0,
            yubi::YieldConvention::EffectiveAnnual
        );

        EXPECT_NEAR(price, 1080.0, 1e-8);
    }
}
TEST(PricingTest, RejectsNonFiniteYields) {
    yubi::Bond bond(
        1000.0,
        0.08,
        "2026-01-01",
        "2028-01-01",
        yubi::PaymentFrequency::SemiAnnual,
        yubi::DayCountConvention::Actual365Fixed
    );

    EXPECT_THROW(
        yubi::PricingEngine::calculate_price(
            bond,
            std::numeric_limits<double>::quiet_NaN(),
            yubi::YieldConvention::EffectiveAnnual
        ),
        std::invalid_argument
    );

    EXPECT_THROW(
        yubi::PricingEngine::calculate_price(
            bond,
            std::numeric_limits<double>::infinity(),
            yubi::YieldConvention::EffectiveAnnual
        ),
        std::invalid_argument
    );

    EXPECT_THROW(
        yubi::PricingEngine::calculate_price(
            bond,
            -std::numeric_limits<double>::infinity(),
            yubi::YieldConvention::EffectiveAnnual
        ),
        std::invalid_argument
    );
}

TEST(PricingTest, RejectsEffectiveAnnualYieldAtMinusOne) {
    yubi::Bond bond(
        1000.0,
        0.08,
        "2026-01-01",
        "2028-01-01",
        yubi::PaymentFrequency::SemiAnnual,
        yubi::DayCountConvention::Actual365Fixed
    );

    EXPECT_THROW(
        yubi::PricingEngine::calculate_price(
            bond,
            -1.0,
            yubi::YieldConvention::EffectiveAnnual
        ),
        std::invalid_argument
    );
}


#include <gtest/gtest.h>
#include <stdexcept>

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

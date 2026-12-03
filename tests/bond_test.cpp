#include <gtest/gtest.h>
#include "bond.hpp"
#include "cashflow.hpp"
#include "pricing_engine.hpp"
TEST(BondTest, AnnualCouponPayment) {
    yubi::Bond bond(
        1000.0, 0.08,
        "2026-01-01", "2031-01-01",
        yubi::PaymentFrequency::Annual
    );

    EXPECT_DOUBLE_EQ(bond.coupon_payment(), 80.0);
}

TEST(BondTest, SemiAnnualCouponPayment) {
    yubi::Bond bond(
        1000.0, 0.08,
        "2026-01-01", "2031-01-01",
        yubi::PaymentFrequency::SemiAnnual
    );

    EXPECT_DOUBLE_EQ(bond.coupon_payment(), 40.0);
}

TEST(BondTest, QuarterlyCouponPayment) {
    yubi::Bond bond(
        2000.0, 0.10,
        "2026-01-01", "2031-01-01",
        yubi::PaymentFrequency::Quarterly
    );

    EXPECT_DOUBLE_EQ(bond.coupon_payment(), 50.0);
}

TEST(BondTest, RejectsInvalidPaymentFrequency) {
    EXPECT_THROW(
        yubi::Bond(
            1000.0, 0.08,
            "2026-01-01", "2031-01-01",
            static_cast<yubi::PaymentFrequency>(3)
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
        yubi::PaymentFrequency::SemiAnnual
    );

    auto schedule = yubi::generate_cash_flows(bond);

    ASSERT_EQ(schedule.size(), 4);

    EXPECT_EQ(schedule[0].payment_date, "2026-07-01");
    EXPECT_DOUBLE_EQ(schedule[0].amount, 40.0);

    EXPECT_EQ(schedule[1].payment_date, "2027-01-01");
    EXPECT_DOUBLE_EQ(schedule[1].amount, 40.0);

    EXPECT_EQ(schedule[2].payment_date, "2027-07-01");
    EXPECT_DOUBLE_EQ(schedule[2].amount, 40.0);

    EXPECT_EQ(schedule[3].payment_date, "2028-01-01");
    EXPECT_DOUBLE_EQ(schedule[3].amount, 1040.0);
}

TEST(CashFlowTest, RejectsUnalignedMaturityDate) {
    yubi::Bond bond(
        1000.0,
        0.08,
        "2026-01-01",
        "2027-02-01",
        yubi::PaymentFrequency::SemiAnnual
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
        yubi::PaymentFrequency::SemiAnnual
    );

    double price =
        yubi::PricingEngine::calculate_price(
    bond,
    0.10,
    yubi::YieldConvention::EffectiveAnnual
);

    EXPECT_NEAR(price, 968.6776390465, 0.000001);
}

TEST(PricingTest, RejectsInvalidYield) {
    yubi::Bond bond(
        1000.0,
        0.08,
        "2026-01-01",
        "2028-01-01",
        yubi::PaymentFrequency::SemiAnnual
    );

    EXPECT_THROW(
        yubi::PricingEngine::calculate_price(bond, -1.0, yubi::YieldConvention::EffectiveAnnual),
        std::invalid_argument
    );
}

TEST(PricingTest, CalculatesPriceWithNominalAnnualYield) {
    yubi::Bond bond(
        1000.0,
        0.08,
        "2026-01-01",
        "2028-01-01",
        yubi::PaymentFrequency::SemiAnnual
    );

    double price =
        yubi::PricingEngine::calculate_price(
            bond,
            0.10,
            yubi::YieldConvention::NominalAnnual
        );

    EXPECT_NEAR(price, 964.5404949584, 0.000001);
}

TEST(PricingTest, RejectsInvalidNominalPeriodicYield) {
    yubi::Bond bond(
        1000.0,
        0.08,
        "2026-01-01",
        "2028-01-01",
        yubi::PaymentFrequency::SemiAnnual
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
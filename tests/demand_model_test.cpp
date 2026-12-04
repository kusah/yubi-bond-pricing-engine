#include "demand_model.hpp"

#include <gtest/gtest.h>

#include <cmath>
#include <limits>
#include <stdexcept>

using yubi::DemandModel;

TEST(DemandModelTest, CalculatesNegativeElasticity) {
    const double elasticity =
        DemandModel::calculate_elasticity(
            100.0, 1000.0,
            110.0, 900.0
        );

    EXPECT_NEAR(
        elasticity,
        std::log(0.9) / std::log(1.1),
        1e-12
    );

    EXPECT_LT(elasticity, 0.0);
}

TEST(DemandModelTest, EstimatesDemandAtReferencePrice) {
    const double demand =
        DemandModel::estimate_demand(
            100.0, 1000.0, 100.0, -1.5
        );

    EXPECT_NEAR(demand, 1000.0, 1e-12);
}

TEST(DemandModelTest, EstimatesDemandAtDifferentPrice) {
    const double demand =
        DemandModel::estimate_demand(
            100.0, 1000.0, 110.0, -1.0
        );

    EXPECT_NEAR(demand, 1000.0 / 1.1, 1e-10);
}

TEST(DemandModelTest, DemandDecreasesWhenPriceIncreases) {
    const double lower_price_demand =
        DemandModel::estimate_demand(
            100.0, 1000.0, 90.0, -1.5
        );

    const double higher_price_demand =
        DemandModel::estimate_demand(
            100.0, 1000.0, 110.0, -1.5
        );

    EXPECT_GT(lower_price_demand, 1000.0);
    EXPECT_LT(higher_price_demand, 1000.0);
    EXPECT_GT(lower_price_demand, higher_price_demand);
}

TEST(DemandModelTest, RejectsNonPositivePrices) {
    EXPECT_THROW(
        DemandModel::calculate_elasticity(
            0.0, 1000.0, 110.0, 900.0
        ),
        std::invalid_argument
    );
}

TEST(DemandModelTest, RejectsNonPositiveQuantities) {
    EXPECT_THROW(
        DemandModel::calculate_elasticity(
            100.0, 0.0, 110.0, 900.0
        ),
        std::invalid_argument
    );
}

TEST(DemandModelTest, RejectsEqualPrices) {
    EXPECT_THROW(
        DemandModel::calculate_elasticity(
            100.0, 1000.0, 100.0, 900.0
        ),
        std::invalid_argument
    );
}

TEST(DemandModelTest, RejectsNonFiniteInputs) {
    EXPECT_THROW(
        DemandModel::estimate_demand(
            100.0,
            1000.0,
            std::numeric_limits<double>::infinity(),
            -1.0
        ),
        std::invalid_argument
    );
}

TEST(DemandModelTest, RejectsDemandOverflow) {
    EXPECT_THROW(
        DemandModel::estimate_demand(
            1.0, 1e308, 1e100, 10.0
        ),
        std::overflow_error
    );
}

TEST(DemandModelTest, CalculatesZeroElasticityForConstantQuantity) {
    const double elasticity =
        DemandModel::calculate_elasticity(
            100.0, 1000.0,
            120.0, 1000.0
        );

    EXPECT_NEAR(elasticity, 0.0, 1e-12);
}

TEST(DemandModelTest, RejectsDemandUnderflow) {
    EXPECT_THROW(
        DemandModel::estimate_demand(
            1.0, 1.0, 1e308, -10.0
        ),
        std::overflow_error
    );
}

TEST(DemandModelTest, RejectsNonPositiveCurrentPrice) {
    EXPECT_THROW(
        DemandModel::estimate_demand(
            100.0, 1000.0, 0.0, -1.0
        ),
        std::invalid_argument
    );
}

#include "bond.hpp"
#include "pricing_engine.hpp"
#include "demand_model.hpp"

#include <benchmark/benchmark.h>


namespace {

using namespace yubi;

const Bond bond_1y(
    1000.0, 0.08, "2026-01-01", "2027-01-01",
    PaymentFrequency::Monthly,
    DayCountConvention::Actual365Fixed
);

const Bond bond_5y(
    1000.0, 0.08, "2026-01-01", "2031-01-01",
    PaymentFrequency::Monthly,
    DayCountConvention::Actual365Fixed
);

const Bond bond_10y(
    1000.0, 0.08, "2026-01-01", "2036-01-01",
    PaymentFrequency::Monthly,
    DayCountConvention::Actual365Fixed
);

const Bond bond_30y(
    1000.0, 0.08, "2026-01-01", "2056-01-01",
    PaymentFrequency::Monthly,
    DayCountConvention::Actual365Fixed
);

const MarketDataSnapshot market_data(
    "2026-01-01",
    YieldCurve({
        {1.0, 0.04},
        {5.0, 0.05},
        {10.0, 0.055},
        {30.0, 0.06}
    })
);

void BM_ScalarPricing_1Y(benchmark::State& state) {
    for (auto _ : state) {
        double result =
            PricingEngine::calculate_price(
                bond_1y, 0.05, YieldConvention::EffectiveAnnual
            );
        benchmark::DoNotOptimize(result);
    }
}

void BM_ScalarPricing_5Y(benchmark::State& state) {
    for (auto _ : state) {
        double result =
            PricingEngine::calculate_price(
                bond_5y, 0.05, YieldConvention::EffectiveAnnual
            );
        benchmark::DoNotOptimize(result);
    }
}

void BM_ScalarPricing_10Y(benchmark::State& state) {
    for (auto _ : state) {
        double result =
            PricingEngine::calculate_price(
                bond_10y, 0.05, YieldConvention::EffectiveAnnual
            );
        benchmark::DoNotOptimize(result);
    }
}

void BM_ScalarPricing_30Y(benchmark::State& state) {
    for (auto _ : state) {
        double result =
            PricingEngine::calculate_price(
                bond_30y, 0.05, YieldConvention::EffectiveAnnual
            );
        benchmark::DoNotOptimize(result);
    }
}

void BM_MarketPricing_5Y(benchmark::State& state) {
    for (auto _ : state) {
        double result =
            PricingEngine::calculate_price(bond_5y, market_data);
        benchmark::DoNotOptimize(result);
    }
}

void BM_MarketPricing_30Y(benchmark::State& state) {
    for (auto _ : state) {
        double result =
            PricingEngine::calculate_price(bond_30y, market_data);
        benchmark::DoNotOptimize(result);
    }
}

void BM_DemandModel(benchmark::State& state) {
    for (auto _ : state) {
        double elasticity =
            DemandModel::calculate_elasticity(
                100.0, 1000.0, 110.0, 900.0
            );

        double result =
            DemandModel::estimate_demand(
                100.0, 1000.0, 120.0, elasticity
            );

        benchmark::DoNotOptimize(result);
    }
}

BENCHMARK(BM_ScalarPricing_1Y);
BENCHMARK(BM_ScalarPricing_5Y);
BENCHMARK(BM_ScalarPricing_10Y);
BENCHMARK(BM_ScalarPricing_30Y);
BENCHMARK(BM_MarketPricing_5Y);
BENCHMARK(BM_MarketPricing_30Y);
BENCHMARK(BM_DemandModel);

}  // namespace

BENCHMARK_MAIN();

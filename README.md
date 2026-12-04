# Yubi High-Precision Bond Pricing Engine

A deterministic C++20 bond pricing engine supporting cash-flow generation, day-count conventions, yield-curve pricing, accrued interest, clean/dirty pricing, and price-elasticity demand estimation.

## Features

- Annual, semi-annual, quarterly, and monthly coupon schedules.
- Actual/360 and Actual/365 Fixed day-count conventions.
- Scalar pricing with nominal and effective annual yield conventions.
- JSON zero-rate yield curves with interpolation and flat extrapolation.
- Clean price, dirty price, and accrued interest.
- Constant-elasticity demand estimation.
- Automated unit and CLI integration tests.
- Google Benchmark performance benchmarks.

## Quick Start

Requirements: Docker Engine or Docker Desktop with WSL integration.

Run the complete workflow:

    ./run.sh

This builds the Docker image, executes the automated test suite, and runs market-pricing and demand-estimation examples.

## Manual Docker Execution

Build:

    docker build -t yubi-bond-pricing-engine:0.1.0 .

Market pricing:

    docker run --rm yubi-bond-pricing-engine:0.1.0

Demand estimation:

    docker run --rm yubi-bond-pricing-engine:0.1.0 demand 100 1000 110 900 120

## Native Build

Requirements: C++20 compiler, CMake, GoogleTest, and nlohmann-json.

    cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
    cmake --build build --parallel 2
    ctest --test-dir build --output-on-failure

## CLI Commands

Scalar pricing:

    bond_engine price FACE COUPON ISSUE_DATE MATURITY_DATE FREQUENCY DAY_COUNT YIELD YIELD_CONVENTION

Market-data pricing:

    bond_engine price-market FACE COUPON ISSUE_DATE MATURITY_DATE FREQUENCY DAY_COUNT MARKET_DATA_JSON

Demand estimation:

    bond_engine demand REFERENCE_PRICE REFERENCE_QUANTITY OBSERVED_PRICE OBSERVED_QUANTITY CURRENT_PRICE

Dates use YYYY-MM-DD. Supported frequencies are 1, 2, 4, and 12. Day-count values are actual360 and actual365fixed. Yield conventions are nominal and effective.

## Market Data

The sample market snapshot is stored in data/market_snapshot.json. It contains a valuation date and an ordered zero-rate yield curve.

## Testing and Benchmarks

The verified Docker build runs 87 tests with zero failures.

Google Benchmark 1.8.3 is used for performance measurements. The recorded baseline and environment metadata are in results/benchmark_baseline.txt.

## Scope and Limitations

The engine currently supports regular coupon schedules only. Business-day adjustments, holiday calendars, ex-coupon rules, and irregular stub periods are not implemented.

Scalar pricing uses the issue date as valuation date and Actual/365 Fixed for discount-time calculation. Market-data pricing uses effective annual zero-rate compounding.

Demand estimates extrapolate from supplied observations and are not causal estimates of investor behaviour.

## Build Performance Benchmarks

Install Google Benchmark 1.8.3, then configure with:

    cmake -S . -B build-bench -DCMAKE_BUILD_TYPE=Release -DBUILD_BENCHMARKS=ON -Dbenchmark_DIR=PATH_TO_GOOGLE_BENCHMARK_CMAKE
    cmake --build build-bench --parallel 2
    ./build-bench/pricing_benchmarks --benchmark_min_time=1s --benchmark_repetitions=5 --benchmark_report_aggregates_only=true

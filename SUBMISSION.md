# Yubi High-Precision Bond Pricing Engine — Technical Submission

## 1. Problem Definition

The objective is to build a deterministic, high-precision and efficient bond pricing engine that handles coupon schedules, day-count conventions, market yield curves and price-sensitive demand estimation. The engine must validate inputs, handle financial edge cases and provide reproducible execution.

## 2. Solution Approach and Use Case

The solution supports scalar-yield and market-data bond valuation. It generates coupon and principal cash flows, discounts future payments, calculates accrued interest, and reports clean and dirty prices. A constant-elasticity model estimates demand from supplied price and quantity observations.

Potential use cases include bond valuation, yield-curve scenario analysis and indicative demand sensitivity analysis.

## 3. UI Design

No graphical user interface is implemented. The application exposes a command-line interface for scalar pricing, market-data pricing and demand estimation.

## 4. System Architecture and Technical Approach

Implemented in C++20 using a modular architecture:

- Bond and cash-flow modules validate instruments and generate regular coupon schedules.
- Day-count module supports Actual/360 and Actual/365 Fixed.
- Pricing engine supports nominal/effective scalar yield conventions and market zero-rate curve valuation.
- Market-data loader parses JSON snapshots using nlohmann-json.
- Demand module implements a constant-elasticity model.
- CMake manages compilation and test targets.

The Docker multi-stage build pins the Ubuntu base image by digest and build dependencies by package version. The build stage compiles the engine and executes tests; the runtime stage contains the executable and sample market data.

## 5. Invariants, Concurrency and Edge Conditions

Validation covers non-finite or non-positive financial inputs, invalid dates, unsupported conventions, reversed date ranges, invalid yield curves, unordered tenors and invalid market-data files. Cash-flow schedules anchor monthly dates to the original issue date to avoid month-end drift. Leap-year and month-end behaviour have regression tests.

The implementation is deterministic and currently uses sequential execution; parallel pricing is not claimed. Regular coupon schedules are supported. Business-day adjustments, holiday calendars, ex-coupon rules and irregular stub periods are outside current scope.

## 6. Empirical Benchmarks and Performance Metrics

Google Benchmark 1.8.3 was used in Release mode with GCC 13.3.0 on WSL2 Ubuntu 24.04 (reported CPU: 4 × 2995.2 MHz). The recorded baseline used five repetitions.

Recorded mean CPU times:

- Scalar pricing: 1Y 7.169 µs; 5Y 36.444 µs; 10Y 66.254 µs; 30Y 199.195 µs.
- Market pricing: 5Y 36.963 µs; 30Y 222.716 µs.
- Demand model: 41.9 ns.

Full baseline and environment metadata are in results/benchmark_baseline.txt. These are environment-specific measurements, not guaranteed production throughput.

The no-cache Docker build completed in 105.81 seconds in the observed environment, including the automated test suite, which passed 89/89 tests.

## 7. Trade-Off Analysis and Scalability Limits

The implementation prioritizes deterministic behaviour, explicit validation and simple integration. Linear interpolation and flat curve extrapolation are straightforward but do not model advanced curve dynamics. Sequential execution avoids concurrency complexity but limits parallel throughput. Regular schedules and the absence of holiday conventions constrain coverage of complex bond contracts. Benchmark results vary with host load and virtualization.

## 8. AI Assistance Audit Log

AI assistance was used for implementation guidance, code review, test-case suggestions, performance investigation, Docker configuration and documentation drafting. Commands and code changes were reviewed and executed in the development environment. Edge-case review emphasized month-end anchoring and leap-year behaviour; regression tests were added for both, along with maturity-date validation tests for market pricing. Final correctness claims are based on executed tests and recorded benchmark output, not AI-generated estimates.

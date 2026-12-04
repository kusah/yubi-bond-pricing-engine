
cmake_minimum_required(VERSION 3.20)

project(YubiBondPricingEngine VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

find_package(GTest 1.14.0 EXACT REQUIRED)
find_package(nlohmann_json 3.11.3 EXACT REQUIRED)
option(BUILD_BENCHMARKS "Build performance benchmarks" OFF)
if(BUILD_BENCHMARKS)
    find_package(benchmark 1.8.3 EXACT REQUIRED)
endif()
# Bond pricing engine
add_executable(
    bond_engine
    src/main.cpp
    src/cashflow.cpp
    src/pricing_engine.cpp
    src/day_count.cpp
    src/market_data.cpp
    src/market_data_loader.cpp
    src/demand_model.cpp
)

target_include_directories(bond_engine PRIVATE include)
target_link_libraries(
    bond_engine
    PRIVATE nlohmann_json::nlohmann_json
)
# Existing bond and pricing tests
add_executable(
    bond_tests
    tests/bond_test.cpp
    src/cashflow.cpp
    src/pricing_engine.cpp
    src/day_count.cpp
    src/market_data.cpp
)

target_include_directories(bond_tests PRIVATE include)

target_link_libraries(
    bond_tests
    PRIVATE GTest::gtest_main
)

# Day-count convention tests
add_executable(
    day_count_tests
    tests/day_count_test.cpp
    src/day_count.cpp
)

target_include_directories(day_count_tests PRIVATE include)

target_link_libraries(
    day_count_tests
    PRIVATE GTest::gtest_main
)

# Market data and yield curve tests

# Market data and market curve pricing tests
add_executable(
    market_data_tests
    tests/market_data_test.cpp
    tests/market_pricing_test.cpp
    src/market_data.cpp
    src/cashflow.cpp
    src/pricing_engine.cpp
    src/day_count.cpp
)

target_include_directories(market_data_tests PRIVATE include)

target_link_libraries(
    market_data_tests
    PRIVATE GTest::gtest_main
)
# Market data JSON loader tests
add_executable(
    market_data_loader_tests
    tests/market_data_loader_test.cpp
    src/market_data_loader.cpp
    src/market_data.cpp
    src/day_count.cpp
)

target_include_directories(
    market_data_loader_tests
    PRIVATE include
)

target_link_libraries(
    market_data_loader_tests
    PRIVATE
        GTest::gtest_main
        nlohmann_json::nlohmann_json
)

# Price elasticity of demand tests
add_executable(
    demand_model_tests
    tests/demand_model_test.cpp
    src/demand_model.cpp
)

target_include_directories(
    demand_model_tests
    PRIVATE include
)

target_link_libraries(
    demand_model_tests
    PRIVATE GTest::gtest_main
)

include(GoogleTest)

gtest_discover_tests(bond_tests)
gtest_discover_tests(day_count_tests)
gtest_discover_tests(market_data_loader_tests)
gtest_discover_tests(market_data_tests)
gtest_discover_tests(demand_model_tests)
# CLI integration tests

add_test(
    NAME CLI.ScalarPricing
    COMMAND bond_engine price
        1000 0.08
        2026-01-01 2028-01-01
        2 actual365fixed
        0.10 effective
)

add_test(
    NAME CLI.MarketDataPricing
    COMMAND bond_engine price-market
        1000 0.08
        2026-01-01 2028-01-01
        1 actual365fixed
        ${CMAKE_SOURCE_DIR}/data/market_snapshot.json
)

add_test(
    NAME CLI.RejectsMissingMarketDataFile
    COMMAND bond_engine price-market
        1000 0.08
        2026-01-01 2028-01-01
        1 actual365fixed
        ${CMAKE_SOURCE_DIR}/data/nonexistent.json
)

set_tests_properties(
    CLI.RejectsMissingMarketDataFile
    PROPERTIES WILL_FAIL TRUE
)

add_test(
    NAME CLI.RejectsInvalidArguments
    COMMAND bond_engine price
        invalid
)

set_tests_properties(
    CLI.RejectsInvalidArguments
    PROPERTIES WILL_FAIL TRUE
)
add_test(
    NAME CLI.DemandPricing
    COMMAND bond_engine demand
        100 1000 110 900 120
)

add_test(
    NAME CLI.DemandRejectsInvalidArguments
    COMMAND bond_engine demand
        100 1000 110
)

add_test(
    NAME CLI.DemandRejectsInvalidInputs
    COMMAND bond_engine demand
        0 1000 110 900 120
)

set_tests_properties(
    CLI.DemandRejectsInvalidArguments
    CLI.DemandRejectsInvalidInputs
    PROPERTIES WILL_FAIL TRUE
)
if(BUILD_BENCHMARKS)

    # Performance benchmarks
    add_executable(
        pricing_benchmarks
        benchmarks/pricing_benchmark.cpp
        src/cashflow.cpp
        src/pricing_engine.cpp
        src/day_count.cpp
        src/market_data.cpp
        src/demand_model.cpp
    )

    target_include_directories(
        pricing_benchmarks
        PRIVATE include
    )

    target_link_libraries(
        pricing_benchmarks
        PRIVATE benchmark::benchmark
    )

endif()

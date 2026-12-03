
cmake_minimum_required(VERSION 3.20)

project(YubiBondPricingEngine VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

find_package(GTest REQUIRED)

add_executable(
    bond_engine
    src/main.cpp
    src/cashflow.cpp
    src/pricing_engine.cpp
)

target_include_directories(bond_engine PRIVATE include)

add_executable(
    bond_tests
    tests/bond_test.cpp
    src/cashflow.cpp
    src/pricing_engine.cpp
)

target_include_directories(bond_tests PRIVATE include)

target_link_libraries(
    bond_tests
    PRIVATE GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(bond_tests)

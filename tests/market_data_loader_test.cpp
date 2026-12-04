
#include <gtest/gtest.h>

#include "market_data_loader.hpp"

#include <filesystem>
#include <fstream>
#include <stdexcept>
#include <string>

using namespace yubi;

class MarketDataLoaderTest : public ::testing::Test {
protected:
    const std::string file_path = "test_market_data.json";

    void write_file(const std::string& content) {
        std::ofstream file(file_path);
        file << content;
    }

    void TearDown() override {
        std::filesystem::remove(file_path);
    }
};

TEST_F(MarketDataLoaderTest, LoadsValidMarketSnapshot) {
    write_file(R"({
        "valuation_date": "2026-01-01",
        "yield_curve": [
            {"tenor_years": 1.0, "zero_rate": 0.04},
            {"tenor_years": 2.0, "zero_rate": 0.06}
        ]
    })");

    auto snapshot =
        MarketDataLoader::load_from_file(file_path);

    EXPECT_EQ(snapshot.valuation_date, "2026-01-01");
    EXPECT_DOUBLE_EQ(
        snapshot.yield_curve.zero_rate_at(1.0), 0.04
    );
    EXPECT_DOUBLE_EQ(
        snapshot.yield_curve.zero_rate_at(2.0), 0.06
    );
}

TEST_F(MarketDataLoaderTest, RejectsMalformedJson) {
    write_file("{ invalid json");

    EXPECT_THROW(
        MarketDataLoader::load_from_file(file_path),
        std::invalid_argument
    );
}

TEST_F(MarketDataLoaderTest, RejectsMissingValuationDate) {
    write_file(R"({
        "yield_curve": [
            {"tenor_years": 1.0, "zero_rate": 0.04}
        ]
    })");

    EXPECT_THROW(
        MarketDataLoader::load_from_file(file_path),
        std::invalid_argument
    );
}

TEST_F(MarketDataLoaderTest, RejectsInvalidValuationDate) {
    write_file(R"({
        "valuation_date": "2026-02-30",
        "yield_curve": [
            {"tenor_years": 1.0, "zero_rate": 0.04}
        ]
    })");

    EXPECT_THROW(
        MarketDataLoader::load_from_file(file_path),
        std::invalid_argument
    );
}

TEST_F(MarketDataLoaderTest, RejectsMissingYieldCurve) {
    write_file(R"({
        "valuation_date": "2026-01-01"
    })");

    EXPECT_THROW(
        MarketDataLoader::load_from_file(file_path),
        std::invalid_argument
    );
}

TEST_F(MarketDataLoaderTest, RejectsMissingCurveFields) {
    write_file(R"({
        "valuation_date": "2026-01-01",
        "yield_curve": [
            {"tenor_years": 1.0}
        ]
    })");

    EXPECT_THROW(
        MarketDataLoader::load_from_file(file_path),
        std::invalid_argument
    );
}

TEST_F(MarketDataLoaderTest, RejectsNonNumericCurveValues) {
    write_file(R"({
        "valuation_date": "2026-01-01",
        "yield_curve": [
            {"tenor_years": "one", "zero_rate": 0.04}
        ]
    })");

    EXPECT_THROW(
        MarketDataLoader::load_from_file(file_path),
        std::invalid_argument
    );
}

TEST_F(MarketDataLoaderTest, RejectsUnorderedCurvePoints) {
    write_file(R"({
        "valuation_date": "2026-01-01",
        "yield_curve": [
            {"tenor_years": 2.0, "zero_rate": 0.06},
            {"tenor_years": 1.0, "zero_rate": 0.04}
        ]
    })");

    EXPECT_THROW(
        MarketDataLoader::load_from_file(file_path),
        std::invalid_argument
    );
}

TEST_F(MarketDataLoaderTest, RejectsEmptyCurve) {
    write_file(R"({
        "valuation_date": "2026-01-01",
        "yield_curve": []
    })");

    EXPECT_THROW(
        MarketDataLoader::load_from_file(file_path),
        std::invalid_argument
    );
}

TEST_F(MarketDataLoaderTest, RejectsNonObjectRoot) {
    write_file("[]");

    EXPECT_THROW(
        MarketDataLoader::load_from_file(file_path),
        std::invalid_argument
    );
}

TEST_F(MarketDataLoaderTest, RejectsMissingFile) {
    EXPECT_THROW(
        MarketDataLoader::load_from_file(
            "nonexistent_market_data.json"
        ),
        std::runtime_error
    );
}

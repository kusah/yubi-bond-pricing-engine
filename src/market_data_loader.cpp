
#include "market_data_loader.hpp"

#include "day_count.hpp"

#include <nlohmann/json.hpp>

#include <fstream>
#include <stdexcept>
#include <string>
#include <vector>
#include <utility>
namespace yubi {

MarketDataSnapshot MarketDataLoader::load_from_file(
    const std::string& file_path
) {
    std::ifstream file(file_path);

    if (!file.is_open()) {
        throw std::runtime_error(
            "Unable to open market data file: " + file_path
        );
    }

    nlohmann::json data;

    try {
        file >> data;
    } catch (const nlohmann::json::parse_error& error) {
        throw std::invalid_argument(
            std::string("Invalid JSON: ") + error.what()
        );
    }

    if (!data.is_object()) {
        throw std::invalid_argument(
            "Market data root must be a JSON object"
        );
    }

    if (!data.contains("valuation_date") ||
        !data["valuation_date"].is_string()) {
        throw std::invalid_argument(
            "valuation_date must be a string"
        );
    }

    if (!data.contains("yield_curve") ||
        !data["yield_curve"].is_array()) {
        throw std::invalid_argument(
            "yield_curve must be an array"
        );
    }

    const std::string valuation_date =
        data["valuation_date"].get<std::string>();

    // Validate the valuation date using the existing date logic.
    DayCount::year_fraction(
        valuation_date,
        valuation_date,
        DayCountConvention::Actual365Fixed
    );

    std::vector<YieldCurvePoint> points;

    for (std::size_t i = 0;
         i < data["yield_curve"].size();
         ++i) {

        const auto& item = data["yield_curve"][i];

        if (!item.is_object()) {
            throw std::invalid_argument(
                "Each yield curve point must be an object"
            );
        }

        if (!item.contains("tenor_years") ||
            !item["tenor_years"].is_number()) {
            throw std::invalid_argument(
                "Each curve point requires numeric tenor_years"
            );
        }

        if (!item.contains("zero_rate") ||
            !item["zero_rate"].is_number()) {
            throw std::invalid_argument(
                "Each curve point requires numeric zero_rate"
            );
        }

        points.push_back({
            item["tenor_years"].get<double>(),
            item["zero_rate"].get<double>()
        });
    }

    // YieldCurve validates non-empty points, finite values,
    // valid rates, positive tenors and strictly increasing tenors.
    return MarketDataSnapshot{
        valuation_date,
        YieldCurve(std::move(points))
    };
}

}

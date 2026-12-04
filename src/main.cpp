
#include <cmath>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <string>
#include "demand_model.hpp"
#include "bond.hpp"
#include "pricing_engine.hpp"
#include "market_data_loader.hpp"
namespace {

yubi::PaymentFrequency parse_frequency(const std::string& value) {
    if (value == "1") return yubi::PaymentFrequency::Annual;
    if (value == "2") return yubi::PaymentFrequency::SemiAnnual;
    if (value == "4") return yubi::PaymentFrequency::Quarterly;
    if (value == "12") return yubi::PaymentFrequency::Monthly;

    throw std::invalid_argument(
        "Frequency must be 1, 2, 4, or 12"
    );
}

yubi::DayCountConvention parse_day_count(
    const std::string& value
) {
    if (value == "actual360") {
        return yubi::DayCountConvention::Actual360;
    }

    if (value == "actual365fixed") {
        return yubi::DayCountConvention::Actual365Fixed;
    }

    throw std::invalid_argument(
        "Day count must be actual360 or actual365fixed"
    );
}

yubi::YieldConvention parse_yield_convention(
    const std::string& value
) {
    if (value == "nominal") {
        return yubi::YieldConvention::NominalAnnual;
    }

    if (value == "effective") {
        return yubi::YieldConvention::EffectiveAnnual;
    }

    throw std::invalid_argument(
        "Yield convention must be nominal or effective"
    );
}

double parse_double(const std::string& value) {
    std::size_t parsed = 0;
    double result = std::stod(value, &parsed);

    if (parsed != value.size() || !std::isfinite(result)) {
        throw std::invalid_argument("Invalid numeric input: " + value);
    }

    return result;
}

void print_usage() {
    std::cerr
        << "Usage:\n"
        << "  bond_engine price <face_value> <coupon_rate> "
        << "<issue_date> <maturity_date> <frequency> "
        << "<day_count> <annual_yield> <yield_convention>\n"
        << "  bond_engine price-market <face_value> <coupon_rate> "
        << "<issue_date> <maturity_date> <frequency> "
        << "<day_count> <market_data_file>\n"
        << "  bond_engine demand <reference_price> "
        << "<reference_quantity> <observed_price> "
        << "<observed_quantity> <current_price>\n\n"
        << "Examples:\n"
        << "  bond_engine price 1000 0.08 2026-01-01 "
        << "2028-01-01 2 actual365fixed 0.10 effective\n"
        << "  bond_engine demand 100.0 1000.0 110.0 900.0 120.0\n";
}

int run_pricing(int argc, char* argv[]) {
    if (argc != 10) {
        print_usage();
        return 1;
    }

    double face_value = parse_double(argv[2]);
    double coupon_rate = parse_double(argv[3]);

    std::string issue_date = argv[4];
    std::string maturity_date = argv[5];

    auto frequency = parse_frequency(argv[6]);
    auto day_count = parse_day_count(argv[7]);

    double annual_yield = parse_double(argv[8]);
    auto yield_convention = parse_yield_convention(argv[9]);

    yubi::Bond bond(
        face_value,
        coupon_rate,
        issue_date,
        maturity_date,
        frequency,
        day_count
    );

    double price = yubi::PricingEngine::calculate_price(
        bond,
        annual_yield,
        yield_convention
    );

    std::cout << std::setprecision(15) << price << '\n';

    return 0;
}
int run_market_pricing(int argc, char* argv[]) {
    if (argc != 9) {
        print_usage();
        return 1;
    }

    double face_value = parse_double(argv[2]);
    double coupon_rate = parse_double(argv[3]);

    std::string issue_date = argv[4];
    std::string maturity_date = argv[5];

    auto frequency = parse_frequency(argv[6]);
    auto day_count = parse_day_count(argv[7]);

    yubi::Bond bond(
        face_value,
        coupon_rate,
        issue_date,
        maturity_date,
        frequency,
        day_count
    );

    auto market_data =
        yubi::MarketDataLoader::load_from_file(argv[8]);

    double price =
        yubi::PricingEngine::calculate_price(bond, market_data);

    std::cout << std::setprecision(15) << price << '\n';

    return 0;
}
int run_demand(int argc, char* argv[]) {
    if (argc != 7) {
        print_usage();
        return 1;
    }

    const double reference_price = parse_double(argv[2]);
    const double reference_quantity = parse_double(argv[3]);
    const double observed_price = parse_double(argv[4]);
    const double observed_quantity = parse_double(argv[5]);
    const double current_price = parse_double(argv[6]);

    const double elasticity =
        yubi::DemandModel::calculate_elasticity(
            reference_price,
            reference_quantity,
            observed_price,
            observed_quantity
        );

    const double estimated_demand =
        yubi::DemandModel::estimate_demand(
            reference_price,
            reference_quantity,
            current_price,
            elasticity
        );

    std::cout << std::setprecision(15)
              << "Price elasticity: " << elasticity << '\n'
              << "Estimated demand: " << estimated_demand << '\n';

    return 0;
}
} // namespace

int main(int argc, char* argv[]) {
    try {
        if (argc > 1 && std::string(argv[1]) == "price") {
            return run_pricing(argc, argv);
        }

        if (argc > 1 && std::string(argv[1]) == "price-market") {
            return run_market_pricing(argc, argv);
        }
        if (argc > 1 && std::string(argv[1]) == "demand") {
            return run_demand(argc, argv);
        }

        std::cout
            << "Yubi Bond Pricing Engine\n"
            << "Use 'bond_engine price' or "
            << "'bond_engine price-market' or "
            << "'bond_engine demand' to calculate a bond price.\n";

        print_usage();
        return 0;

    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }
}


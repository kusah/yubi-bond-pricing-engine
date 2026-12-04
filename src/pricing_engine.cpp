
#include "pricing_engine.hpp"
#include "cashflow.hpp"
#include "day_count.hpp"

#include <chrono>
#include <cmath>
#include <stdexcept>
#include <vector>

namespace yubi {

namespace {

double calculate_market_price_from_schedule(
    const Bond& bond,
    const MarketDataSnapshot& market_data,
    const std::vector<CashFlow>& schedule
) {
    // Parse and validate the market valuation date once.
    const auto valuation_day =
        DayCount::parse(market_data.valuation_date);

    const auto issue_day =
        DayCount::parse(bond.issue_date);

    const auto maturity_day =
        DayCount::parse(bond.maturity_date);

    if (valuation_day < issue_day) {
        throw std::invalid_argument(
            "Valuation date cannot precede bond issue date"
        );
    }

    if (valuation_day >= maturity_day) {
        throw std::invalid_argument(
            "Valuation date must be before bond maturity"
        );
    }

    double present_value = 0.0;

    for (const auto& cashflow : schedule) {
        // Ignore cash flows that have already been paid.
        if (cashflow.payment_day <= valuation_day) {
            continue;
        }

        const double time = DayCount::year_fraction(
            valuation_day,
            cashflow.payment_day,
            DayCountConvention::Actual365Fixed
        );

        const double zero_rate =
            market_data.yield_curve.zero_rate_at(time);

        // Effective annual compounding.
        const double discount_factor = std::pow(
            1.0 + zero_rate,
            time
        );

        if (!std::isfinite(discount_factor) ||
            discount_factor <= 0.0) {
            throw std::overflow_error(
                "Invalid market curve discount factor"
            );
        }

        present_value +=
            cashflow.amount / discount_factor;

        if (!std::isfinite(present_value)) {
            throw std::overflow_error(
                "Market curve present value calculation overflow"
            );
        }
    }

    return present_value;
}

} // anonymous namespace


double PricingEngine::calculate_price(
    const Bond& bond,
    double annual_yield,
    YieldConvention convention
) {
    if (!std::isfinite(annual_yield)) {
        throw std::invalid_argument(
            "Annual yield must be finite"
        );
    }

    const int frequency =
        static_cast<int>(bond.payment_frequency);

    if (frequency != 1 && frequency != 2 &&
        frequency != 4 && frequency != 12) {
        throw std::invalid_argument(
            "Invalid payment frequency"
        );
    }

    double periodic_yield = 0.0;

    switch (convention) {
        case YieldConvention::NominalAnnual:
            periodic_yield = annual_yield / frequency;
            break;

        case YieldConvention::EffectiveAnnual:
            if (annual_yield <= -1.0) {
                throw std::invalid_argument(
                    "Effective annual yield must be greater than -100%"
                );
            }
            break;

        default:
            throw std::invalid_argument(
                "Unsupported yield convention"
            );
    }

    if (convention == YieldConvention::NominalAnnual &&
        (!std::isfinite(periodic_yield) ||
         periodic_yield <= -1.0)) {
        throw std::invalid_argument(
            "Invalid nominal periodic yield"
        );
    }

    const auto schedule = generate_cash_flows(bond);

    // Parse issue date once.
    const auto issue_day =
        DayCount::parse(bond.issue_date);

    double present_value = 0.0;

    for (const auto& cashflow : schedule) {
        const double time = DayCount::year_fraction(
            issue_day,
            cashflow.payment_day,
            DayCountConvention::Actual365Fixed
        );

        double discount_factor = 0.0;

        if (convention == YieldConvention::EffectiveAnnual) {
            discount_factor = std::pow(
                1.0 + annual_yield,
                time
            );
        } else {
            discount_factor = std::pow(
                1.0 + periodic_yield,
                frequency * time
            );
        }

        if (!std::isfinite(discount_factor) ||
            discount_factor <= 0.0) {
            throw std::overflow_error(
                "Invalid discount factor"
            );
        }

        present_value +=
            cashflow.amount / discount_factor;

        if (!std::isfinite(present_value)) {
            throw std::overflow_error(
                "Present value calculation overflow"
            );
        }
    }

    return present_value;
}


PriceResult PricingEngine::calculate_clean_dirty_price(
    const Bond& bond,
    const MarketDataSnapshot& market_data,
    const std::string& settlement_date
) {
    // Parse and validate settlement date once.
    const auto settlement_day =
        DayCount::parse(settlement_date);

    // Settlement and market valuation dates must match.
    if (settlement_date != market_data.valuation_date) {
        throw std::invalid_argument(
            "Settlement date must match market valuation date"
        );
    }

    const auto issue_day =
        DayCount::parse(bond.issue_date);

    const auto maturity_day =
        DayCount::parse(bond.maturity_date);

    if (settlement_day < issue_day ||
        settlement_day >= maturity_day) {
        throw std::invalid_argument(
            "Settlement date must be on or after issue date and before maturity"
        );
    }

    // Generate the schedule only once.
    const auto schedule = generate_cash_flows(bond);

    const double dirty_price =
        calculate_market_price_from_schedule(
            bond, market_data, schedule
        );

    double accrued_interest = 0.0;

    auto previous_coupon_day = issue_day;

    for (const auto& cashflow : schedule) {
        if (settlement_day == cashflow.payment_day) {
            // Coupon has just been paid.
            accrued_interest = 0.0;
            break;
        }

        if (settlement_day < cashflow.payment_day) {
            const double accrued_fraction =
                DayCount::year_fraction(
                    previous_coupon_day,
                    settlement_day,
                    bond.day_count_convention
                );

            accrued_interest =
                bond.face_value *
                bond.coupon_rate *
                accrued_fraction;

            break;
        }

        previous_coupon_day = cashflow.payment_day;
    }

    const double clean_price =
        dirty_price - accrued_interest;

    if (!std::isfinite(accrued_interest) ||
        !std::isfinite(clean_price)) {
        throw std::overflow_error(
            "Clean or accrued price calculation overflow"
        );
    }

    return {
        dirty_price,
        accrued_interest,
        clean_price
    };
}


double PricingEngine::calculate_price(
    const Bond& bond,
    const MarketDataSnapshot& market_data
) {
    const auto schedule = generate_cash_flows(bond);

    return calculate_market_price_from_schedule(
        bond,
        market_data,
        schedule
    );
}

} // namespace yubi

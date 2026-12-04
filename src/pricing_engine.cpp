
#include "pricing_engine.hpp"
#include "cashflow.hpp"
#include "day_count.hpp"

#include <cmath>
#include <stdexcept>

namespace yubi {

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

    auto schedule = generate_cash_flows(bond);

    double present_value = 0.0;

    for (const auto& cashflow : schedule) {

        // Use Actual/365 Fixed to measure time from
        // the issue date to the payment date.
        const double time = DayCount::year_fraction(
            bond.issue_date,
            cashflow.payment_date,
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

        present_value += cashflow.amount / discount_factor;

        if (!std::isfinite(present_value)) {
            throw std::overflow_error(
                "Present value calculation overflow"
            );
        }
    }

    return present_value;
}

double PricingEngine::calculate_price(
    const Bond& bond,
    const MarketDataSnapshot& market_data
) {
    // Validate the valuation date.
    DayCount::year_fraction(
        market_data.valuation_date,
        market_data.valuation_date,
        DayCountConvention::Actual365Fixed
    );

    if (market_data.valuation_date < bond.issue_date) {
        throw std::invalid_argument(
            "Valuation date cannot precede bond issue date"
        );
    }

    const auto schedule = generate_cash_flows(bond);

    double present_value = 0.0;

    for (const auto& cashflow : schedule) {

        // Ignore cash flows that have already been paid.
        if (cashflow.payment_date <= market_data.valuation_date) {
            continue;
        }

        // Measure remaining time from valuation date.
        const double time = DayCount::year_fraction(
            market_data.valuation_date,
            cashflow.payment_date,
            DayCountConvention::Actual365Fixed
        );

        // Obtain the zero rate for this cash-flow maturity.
        const double zero_rate =
            market_data.yield_curve.zero_rate_at(time);

        // Initial curve convention: effective annual compounding.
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

        present_value += cashflow.amount / discount_factor;

        if (!std::isfinite(present_value)) {
            throw std::overflow_error(
                "Market curve present value calculation overflow"
            );
        }
    }

    return present_value;
}

}

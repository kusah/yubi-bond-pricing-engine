
#include "pricing_engine.hpp"
#include "cashflow.hpp"

#include <cmath>
#include <stdexcept>

namespace yubi {

double PricingEngine::calculate_price(
    const Bond& bond,
    double annual_yield,
    YieldConvention convention
) {
    if (!std::isfinite(annual_yield)) {
        throw std::invalid_argument("Annual yield must be finite");
    }

    const int frequency =
        static_cast<int>(bond.payment_frequency);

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

            periodic_yield =
                std::pow(1.0 + annual_yield,
                         1.0 / frequency) - 1.0;
            break;

        default:
            throw std::invalid_argument("Unsupported yield convention");
    }

    if (!std::isfinite(periodic_yield) || periodic_yield <= -1.0) {
        throw std::invalid_argument("Invalid periodic yield");
    }

    auto schedule = generate_cash_flows(bond);

    double present_value = 0.0;

    for (std::size_t i = 0; i < schedule.size(); ++i) {
        double discount_factor =
            std::pow(
                1.0 + periodic_yield,
                static_cast<double>(i + 1)
            );

        present_value +=
            schedule[i].amount / discount_factor;
    }

    return present_value;
}

}

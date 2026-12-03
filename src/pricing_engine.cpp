
#include "pricing_engine.hpp"
#include "cashflow.hpp"

#include <cmath>
#include <stdexcept>

namespace yubi {

double PricingEngine::calculate_price(
    const Bond& bond,
    double annual_yield
) {
    if (!std::isfinite(annual_yield) || annual_yield <= -1.0) {
        throw std::invalid_argument("Invalid annual yield");
    }

    auto schedule = generate_cash_flows(bond);

    int frequency =
        static_cast<int>(bond.payment_frequency);

    // Convert annual effective yield to per-period yield.
    double periodic_yield =
        std::pow(1.0 + annual_yield, 1.0 / frequency) - 1.0;

    double present_value = 0.0;

    for (std::size_t i = 0; i < schedule.size(); ++i) {
        double discount_factor =
            std::pow(1.0 + periodic_yield,
                     static_cast<double>(i + 1));

        present_value +=
            schedule[i].amount / discount_factor;
    }

    return present_value;
}

}

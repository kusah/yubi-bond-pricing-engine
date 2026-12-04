#include "demand_model.hpp"

#include <cmath>
#include <limits>
#include <stdexcept>

namespace yubi {

double DemandModel::calculate_elasticity(
    double reference_price,
    double reference_quantity,
    double observed_price,
    double observed_quantity
) {
    if (!std::isfinite(reference_price) ||
        !std::isfinite(reference_quantity) ||
        !std::isfinite(observed_price) ||
        !std::isfinite(observed_quantity)) {
        throw std::invalid_argument(
            "Demand observations must be finite"
        );
    }

    if (reference_price <= 0.0 ||
        observed_price <= 0.0 ||
        reference_quantity <= 0.0 ||
        observed_quantity <= 0.0) {
        throw std::invalid_argument(
            "Prices and quantities must be positive"
        );
    }

    if (reference_price == observed_price) {
        throw std::invalid_argument(
            "Prices must differ to calculate elasticity"
        );
    }

    const double elasticity =
        (std::log(observed_quantity) -
         std::log(reference_quantity)) /
        (std::log(observed_price) -
         std::log(reference_price));

    if (!std::isfinite(elasticity)) {
        throw std::overflow_error(
            "Elasticity calculation overflow"
        );
    }

    return elasticity;
}

double DemandModel::estimate_demand(
    double reference_price,
    double reference_quantity,
    double current_price,
    double elasticity
) {
    if (!std::isfinite(reference_price) ||
        !std::isfinite(reference_quantity) ||
        !std::isfinite(current_price) ||
        !std::isfinite(elasticity)) {
        throw std::invalid_argument(
            "Demand model inputs must be finite"
        );
    }

    if (reference_price <= 0.0 ||
        reference_quantity <= 0.0 ||
        current_price <= 0.0) {
        throw std::invalid_argument(
            "Prices and reference quantity must be positive"
        );
    }

    const double log_quantity =
        std::log(reference_quantity) +
        elasticity *
        (std::log(current_price) - std::log(reference_price));

    if (log_quantity > std::log(
            std::numeric_limits<double>::max())) {
        throw std::overflow_error(
            "Demand estimation overflow"
        );
    }

    const double estimated_quantity = std::exp(log_quantity);

    if (!std::isfinite(estimated_quantity) ||
        estimated_quantity <= 0.0) {
        throw std::overflow_error(
            "Demand estimation out of range"
        );
    }

    return estimated_quantity;
}

}
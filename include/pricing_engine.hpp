
#pragma once

#include "bond.hpp"
#include "market_data.hpp"

namespace yubi {

enum class YieldConvention {
    NominalAnnual,
    EffectiveAnnual
};

class PricingEngine {
public:
    static double calculate_price(
        const Bond& bond,
        double annual_yield,
        YieldConvention convention
    );

    static double calculate_price(
        const Bond& bond,
        const MarketDataSnapshot& market_data
    );
};

}

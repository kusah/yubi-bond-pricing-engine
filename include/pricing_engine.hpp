
#pragma once

#include "bond.hpp"
#include "market_data.hpp"

#include <string>

namespace yubi {

enum class YieldConvention {
    NominalAnnual,
    EffectiveAnnual
};

struct PriceResult {
    double dirty_price;
    double accrued_interest;
    double clean_price;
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

    static PriceResult calculate_clean_dirty_price(
        const Bond& bond,
        const MarketDataSnapshot& market_data,
        const std::string& settlement_date
    );
};

}

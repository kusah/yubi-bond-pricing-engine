
#pragma once

#include "bond.hpp"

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
};

}

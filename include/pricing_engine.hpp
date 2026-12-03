
#pragma once

#include "bond.hpp"

namespace yubi {

class PricingEngine {
public:
    static double calculate_price(
        const Bond& bond,
        double annual_yield
    );
};

}

#pragma once

namespace yubi {

class DemandModel {
public:
    static double calculate_elasticity(
        double reference_price,
        double reference_quantity,
        double observed_price,
        double observed_quantity
    );

    static double estimate_demand(
        double reference_price,
        double reference_quantity,
        double current_price,
        double elasticity
    );
};

}

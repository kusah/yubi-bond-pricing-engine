
#pragma once

#include "bond.hpp"

#include <string>
#include <vector>

namespace yubi {

struct CashFlow {
    std::string payment_date;
    double amount;
};

std::vector<CashFlow> generate_cash_flows(const Bond& bond);

}

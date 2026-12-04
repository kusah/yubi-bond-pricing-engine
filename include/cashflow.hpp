#pragma once

#include "bond.hpp"

#include <chrono>
#include <string>
#include <vector>

namespace yubi {

struct CashFlow {
    std::string payment_date;
    double amount;
    std::chrono::sys_days payment_day;
};

std::vector<CashFlow> generate_cash_flows(const Bond& bond);

}

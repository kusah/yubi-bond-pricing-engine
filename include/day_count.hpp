#pragma once

#include <chrono>
#include <string>

namespace yubi {

enum class DayCountConvention {
    Actual360,
    Actual365Fixed
};

class DayCount {
public:
    static std::chrono::sys_days parse(
        const std::string& date
    );

    static double year_fraction(
        const std::string& start_date,
        const std::string& end_date,
        DayCountConvention convention
    );

    static double year_fraction(
        std::chrono::sys_days start_date,
        std::chrono::sys_days end_date,
        DayCountConvention convention
    );
};

}

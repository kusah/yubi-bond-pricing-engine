#pragma once

#include <string>

namespace yubi {

enum class DayCountConvention {
    Actual360,
    Actual365Fixed
};

class DayCount {
public:
    static double year_fraction(
        const std::string& start_date,
        const std::string& end_date,
        DayCountConvention convention
    );
};

};
#include "day_count.hpp"

#include <charconv>
#include <chrono>
#include <stdexcept>
#include <string>
#include <system_error>

namespace yubi {

namespace {

std::chrono::year_month_day parse_date(
    const std::string& date
) {
    if (date.size() != 10 ||
        date[4] != '-' ||
        date[7] != '-') {
        throw std::invalid_argument(
            "Date must use YYYY-MM-DD format"
        );
    }

    int year_value = 0;
    unsigned int month_value = 0;
    unsigned int day_value = 0;

    auto parse_number = [](
        const char* first,
        const char* last,
        auto& value
    ) {
        auto result = std::from_chars(
            first, last, value
        );

        if (result.ec != std::errc{} ||
            result.ptr != last) {
            throw std::invalid_argument(
                "Date contains invalid characters"
            );
        }
    };

    parse_number(
        date.data(),
        date.data() + 4,
        year_value
    );

    parse_number(
        date.data() + 5,
        date.data() + 7,
        month_value
    );

    parse_number(
        date.data() + 8,
        date.data() + 10,
        day_value
    );

    std::chrono::year_month_day parsed_date{
        std::chrono::year{year_value},
        std::chrono::month{month_value},
        std::chrono::day{day_value}
    };

    if (!parsed_date.ok()) {
        throw std::invalid_argument(
            "Invalid calendar date"
        );
    }

    return parsed_date;
}

}

std::chrono::sys_days DayCount::parse(
    const std::string& date
) {
    return std::chrono::sys_days{
        parse_date(date)
    };
}

double DayCount::year_fraction(
    std::chrono::sys_days start_date,
    std::chrono::sys_days end_date,
    DayCountConvention convention
) {
    const auto actual_days =
        (end_date - start_date).count();

    if (actual_days < 0) {
        throw std::invalid_argument(
            "End date cannot be earlier than start date"
        );
    }

    int basis = 0;

    switch (convention) {
        case DayCountConvention::Actual360:
            basis = 360;
            break;

        case DayCountConvention::Actual365Fixed:
            basis = 365;
            break;

        default:
            throw std::invalid_argument(
                "Unsupported day-count convention"
            );
    }

    return static_cast<double>(actual_days) / basis;
}

double DayCount::year_fraction(
    const std::string& start_date,
    const std::string& end_date,
    DayCountConvention convention
) {
    const auto start = parse(start_date);
    const auto end = parse(end_date);

    return year_fraction(
        start,
        end,
        convention
    );
}

}

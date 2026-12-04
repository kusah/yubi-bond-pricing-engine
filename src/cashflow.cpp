
#include "cashflow.hpp"
#include "day_count.hpp"

#include <algorithm>
#include <chrono>
#include <iomanip>
#include <sstream>
#include <stdexcept>

namespace yubi {

using namespace std::chrono;

static sys_days parse_date(const std::string& date) {
    if (date.size() != 10 ||
        date[4] != '-' || date[7] != '-') {
        throw std::invalid_argument("Invalid date format");
    }

    try {
        int year = std::stoi(date.substr(0, 4));
        unsigned month = std::stoi(date.substr(5, 2));
        unsigned day = std::stoi(date.substr(8, 2));

        year_month_day ymd{
            std::chrono::year{year},
            std::chrono::month{month},
            std::chrono::day{day}
        };

        if (!ymd.ok()) {
            throw std::invalid_argument("Invalid calendar date");
        }

        return sys_days{ymd};
    }
    catch (const std::invalid_argument&) {
        throw;
    }
    catch (...) {
        throw std::invalid_argument("Invalid date value");
    }
}

static sys_days add_months_clamped(sys_days start, int months_to_add) {
    year_month_day original{start};

    year_month target_month =
        original.year() / original.month() + months{months_to_add};

    year_month_day_last last_day{
        target_month.year(),
        month_day_last{target_month.month()}
    };

    unsigned day = std::min(
        unsigned(original.day()),
        unsigned(last_day.day())
    );

    return sys_days{
        target_month.year() / target_month.month() /
        std::chrono::day{day}
    };
}

static std::string format_date(sys_days date) {
    year_month_day ymd{date};

    std::ostringstream output;
    output << std::setfill('0')
           << std::setw(4) << int(ymd.year()) << '-'
           << std::setw(2) << unsigned(ymd.month()) << '-'
           << std::setw(2) << unsigned(ymd.day());

    return output.str();
}

std::vector<CashFlow> generate_cash_flows(const Bond& bond) {
    sys_days issue = parse_date(bond.issue_date);
    sys_days maturity = parse_date(bond.maturity_date);

    if (maturity <= issue) {
        throw std::invalid_argument(
            "Maturity date must be after issue date"
        );
    }

    int frequency = static_cast<int>(bond.payment_frequency);

    if (frequency != 1 && frequency != 2 &&
        frequency != 4 && frequency != 12) {
        throw std::invalid_argument("Invalid payment frequency");
    }

    int months_per_period = 12 / frequency;

    std::vector<CashFlow> schedule;

    sys_days previous_payment = issue;

    for (int period = 1; ; ++period) {
        sys_days payment_date =
            add_months_clamped(issue, period * months_per_period);

        if (payment_date > maturity) {
            throw std::invalid_argument(
                "Maturity date does not align with regular coupon schedule"
            );
        }

        double year_fraction = DayCount::year_fraction(
            format_date(previous_payment),
            format_date(payment_date),
            bond.day_count_convention
        );

        double coupon =
            bond.face_value * bond.coupon_rate * year_fraction;

        double amount = coupon;

        if (payment_date == maturity) {
            amount += bond.face_value;
        }

        schedule.push_back({
            format_date(payment_date),
            amount
        });

        if (payment_date == maturity) {
            break;
        }

        previous_payment = payment_date;
    }

    return schedule;
}

}

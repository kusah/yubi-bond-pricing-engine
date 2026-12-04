
#pragma once

#include <cmath>
#include <stdexcept>
#include <string>
#include <utility>

#include "day_count.hpp"

namespace yubi {

enum class PaymentFrequency {
    Annual = 1,
    SemiAnnual = 2,
    Quarterly = 4,
    Monthly = 12
};

struct Bond {
    double face_value;
    double coupon_rate;
    std::string issue_date;
    std::string maturity_date;
    PaymentFrequency payment_frequency;
    DayCountConvention day_count_convention;

    Bond(
        double face,
        double coupon,
        std::string issue,
        std::string maturity,
        PaymentFrequency frequency,
        DayCountConvention day_count
    )
        : face_value(face),
          coupon_rate(coupon),
          issue_date(std::move(issue)),
          maturity_date(std::move(maturity)),
          payment_frequency(frequency),
          day_count_convention(day_count)
    {
        if (!std::isfinite(face_value) || face_value <= 0.0) {
            throw std::invalid_argument(
                "Face value must be finite and positive"
            );
        }

        if (!std::isfinite(coupon_rate) || coupon_rate < 0.0) {
            throw std::invalid_argument(
                "Coupon rate must be finite and non-negative"
            );
        }

        int frequency_int = static_cast<int>(frequency);

        if (frequency_int != 1 &&
            frequency_int != 2 &&
            frequency_int != 4 &&
            frequency_int != 12) {
            throw std::invalid_argument(
                "Invalid payment frequency"
            );
        }

        if (day_count_convention != DayCountConvention::Actual360 &&
            day_count_convention != DayCountConvention::Actual365Fixed) {
            throw std::invalid_argument(
                "Invalid day-count convention"
            );
        }
    }

    double coupon_payment() const {
        return face_value * coupon_rate /
               static_cast<int>(payment_frequency);
    }
};

}

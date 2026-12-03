
#pragma once

#include <string>
#include <stdexcept>
#include <utility>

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

    Bond(
        double face,
        double coupon,
        std::string issue,
        std::string maturity,
        PaymentFrequency frequency
    )
        : face_value(face),
          coupon_rate(coupon),
          issue_date(std::move(issue)),
          maturity_date(std::move(maturity)),
          payment_frequency(frequency)
    {
        if (face_value <= 0.0) {
            throw std::invalid_argument(
                "Face value must be positive"
            );
        }

        if (coupon_rate < 0.0) {
            throw std::invalid_argument(
                "Coupon rate cannot be negative"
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
    }

    double coupon_payment() const {
        double annual_coupon = face_value * coupon_rate;

        return annual_coupon /
               static_cast<int>(payment_frequency);
    }
};

}

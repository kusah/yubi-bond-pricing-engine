
#include <iostream>
#include "bond.hpp"

int main() {
    try {
        yubi::Bond bond(
            1000.0,
            0.08,
            "2026-01-01",
            "2031-01-01",
            yubi::PaymentFrequency::Annual,
            yubi::DayCountConvention::Actual365Fixed
        );

        std::cout << "Bond Details\n";
        std::cout << "-------------------------\n";
        std::cout << "Face Value: " << bond.face_value << '\n';
        std::cout << "Coupon Rate: "
                  << bond.coupon_rate * 100 << "%\n";
        std::cout << "Issue Date: " << bond.issue_date << '\n';
        std::cout << "Maturity Date: " << bond.maturity_date << '\n';
        std::cout << "Payment Frequency: "
                  << static_cast<int>(bond.payment_frequency)
                  << " times per year\n";
        std::cout << "Coupon Payment: "
                  << bond.coupon_payment() << '\n';

    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }

    return 0;
}

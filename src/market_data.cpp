
#include "market_data.hpp"

#include <cmath>
#include <stdexcept>
#include <utility>

namespace yubi {

YieldCurve::YieldCurve(std::vector<YieldCurvePoint> points)
    : points_(std::move(points)) {

    if (points_.empty()) {
        throw std::invalid_argument(
            "Yield curve must contain at least one point"
        );
    }

    for (std::size_t i = 0; i < points_.size(); ++i) {
        const auto& point = points_[i];

        if (!std::isfinite(point.tenor_years) ||
            point.tenor_years <= 0.0) {
            throw std::invalid_argument(
                "Yield curve tenor must be finite and positive"
            );
        }

        if (!std::isfinite(point.zero_rate) ||
            point.zero_rate <= -1.0) {
            throw std::invalid_argument(
                "Zero rate must be finite and greater than -100%"
            );
        }

        if (i > 0 &&
            point.tenor_years <= points_[i - 1].tenor_years) {
            throw std::invalid_argument(
                "Yield curve tenors must be strictly increasing"
            );
        }
    }
}

double YieldCurve::zero_rate_at(double tenor_years) const {
    if (!std::isfinite(tenor_years) || tenor_years <= 0.0) {
        throw std::invalid_argument(
            "Requested tenor must be finite and positive"
        );
    }

    if (points_.size() == 1 ||
        tenor_years <= points_.front().tenor_years) {
        return points_.front().zero_rate;
    }

    if (tenor_years >= points_.back().tenor_years) {
        return points_.back().zero_rate;
    }

    for (std::size_t i = 1; i < points_.size(); ++i) {
        const auto& left = points_[i - 1];
        const auto& right = points_[i];

        if (tenor_years <= right.tenor_years) {
            const double weight =
                (tenor_years - left.tenor_years) /
                (right.tenor_years - left.tenor_years);

            return left.zero_rate +
                weight * (right.zero_rate - left.zero_rate);
        }
    }

    throw std::runtime_error("Yield curve interpolation failed");
}

const std::vector<YieldCurvePoint>&
YieldCurve::points() const noexcept {
    return points_;
}

}

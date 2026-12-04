
#pragma once

#include <string>
#include <vector>

namespace yubi {

struct YieldCurvePoint {
    double tenor_years;
    double zero_rate;
};

class YieldCurve {
public:
    explicit YieldCurve(std::vector<YieldCurvePoint> points);

    double zero_rate_at(double tenor_years) const;

    const std::vector<YieldCurvePoint>& points() const noexcept;

private:
    std::vector<YieldCurvePoint> points_;
};

struct MarketDataSnapshot {
    std::string valuation_date;
    YieldCurve yield_curve;
};

}

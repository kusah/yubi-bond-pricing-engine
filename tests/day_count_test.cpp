
#include <gtest/gtest.h>

#include "day_count.hpp"

#include <cmath>
#include <stdexcept>

using namespace yubi;

TEST(DayCountTest, CalculatesActual360) {
    double result = DayCount::year_fraction(
        "2026-01-01",
        "2026-04-01",
        DayCountConvention::Actual360
    );

    EXPECT_NEAR(result, 0.25, 1e-12);
}

TEST(DayCountTest, CalculatesActual365Fixed) {
    double result = DayCount::year_fraction(
        "2026-01-01",
        "2026-04-01",
        DayCountConvention::Actual365Fixed
    );

    EXPECT_NEAR(result, 90.0 / 365.0, 1e-12);
}

TEST(DayCountTest, HandlesLeapYearForActual360) {
    double result = DayCount::year_fraction(
        "2028-02-28",
        "2028-03-01",
        DayCountConvention::Actual360
    );

    EXPECT_NEAR(result, 2.0 / 360.0, 1e-12);
}

TEST(DayCountTest, Actual365FixedUses365DuringLeapYear) {
    double result = DayCount::year_fraction(
        "2028-02-28",
        "2028-03-01",
        DayCountConvention::Actual365Fixed
    );

    EXPECT_NEAR(result, 2.0 / 365.0, 1e-12);
}

TEST(DayCountTest, SameDatesReturnZero) {
    double result = DayCount::year_fraction(
        "2026-05-10",
        "2026-05-10",
        DayCountConvention::Actual360
    );

    EXPECT_DOUBLE_EQ(result, 0.0);
}

TEST(DayCountTest, RejectsInvalidCalendarDate) {
    EXPECT_THROW(
        DayCount::year_fraction(
            "2026-02-30",
            "2026-03-01",
            DayCountConvention::Actual360
        ),
        std::invalid_argument
    );
}

TEST(DayCountTest, RejectsInvalidDateFormat) {
    EXPECT_THROW(
        DayCount::year_fraction(
            "01-02-2026",
            "2026-03-01",
            DayCountConvention::Actual360
        ),
        std::invalid_argument
    );
}

TEST(DayCountTest, RejectsEndDateBeforeStartDate) {
    EXPECT_THROW(
        DayCount::year_fraction(
            "2026-04-01",
            "2026-01-01",
            DayCountConvention::Actual360
        ),
        std::invalid_argument
    );
}

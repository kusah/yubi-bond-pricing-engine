
import calendar
import math
import subprocess
from datetime import date
from pathlib import Path


ENGINE = (
    Path(__file__).resolve().parents[1]
    / "build"
    / "bond_engine"
)

TOLERANCE = 1e-9


def year_fraction_actual(start_date, end_date, basis):
    days = (end_date - start_date).days
    return days / basis


def add_months_clamped(original_date, months_to_add):
    month_index = (
        original_date.year * 12
        + original_date.month - 1
        + months_to_add
    )

    year = month_index // 12
    month = month_index % 12 + 1

    day = min(
        original_date.day,
        calendar.monthrange(year, month)[1]
    )

    return date(year, month, day)


def calculate_bond_price(
    face_value,
    coupon_rate,
    payment_frequency,
    annual_yield,
    issue_date,
    maturity_date,
    day_count="actual365fixed",
    yield_convention="effective",
):
    start = date.fromisoformat(issue_date)
    maturity = date.fromisoformat(maturity_date)

    if face_value <= 0:
        raise ValueError("Face value must be positive")

    if coupon_rate < 0:
        raise ValueError("Coupon rate cannot be negative")

    if payment_frequency not in (1, 2, 4, 12):
        raise ValueError("Invalid payment frequency")

    if maturity <= start:
        raise ValueError("Maturity must be after issue date")

    if day_count == "actual360":
        coupon_basis = 360
    elif day_count == "actual365fixed":
        coupon_basis = 365
    else:
        raise ValueError("Unsupported day-count convention")

    if not math.isfinite(annual_yield):
        raise ValueError("Yield must be finite")

    if yield_convention == "effective":
        if annual_yield <= -1:
            raise ValueError("Effective yield must be greater than -1")

    elif yield_convention == "nominal":
        periodic_yield = annual_yield / payment_frequency

        if periodic_yield <= -1:
            raise ValueError("Invalid nominal periodic yield")

    else:
        raise ValueError("Unsupported yield convention")

    months_per_period = 12 // payment_frequency

    previous_payment = start
    price = 0.0
    period = 1

    while True:
        payment_date = add_months_clamped(
            start,
            period * months_per_period
        )

        if payment_date > maturity:
            raise ValueError(
                "Maturity does not align with regular coupon schedule"
            )

        coupon_fraction = year_fraction_actual(
            previous_payment,
            payment_date,
            coupon_basis
        )

        coupon = face_value * coupon_rate * coupon_fraction

        amount = coupon

        if payment_date == maturity:
            amount += face_value

        # The C++ engine uses Actual/365 Fixed for discounting time.
        time = year_fraction_actual(start, payment_date, 365)

        if yield_convention == "effective":
            discount_factor = (1 + annual_yield) ** time
        else:
            discount_factor = (
                (1 + periodic_yield)
                ** (payment_frequency * time)
            )

        price += amount / discount_factor

        if payment_date == maturity:
            break

        previous_payment = payment_date
        period += 1

    return price


def run_cpp_engine(case):
    if not ENGINE.is_file():
        raise FileNotFoundError(
            f"C++ executable not found: {ENGINE}\n"
            "Build the project first using: cmake --build build"
        )

    command = [
        str(ENGINE),
        "price",
        str(case["face_value"]),
        str(case["coupon_rate"]),
        case["issue_date"],
        case["maturity_date"],
        str(case["payment_frequency"]),
        case["day_count"],
        str(case["annual_yield"]),
        case["yield_convention"],
    ]

    result = subprocess.run(
        command,
        check=True,
        capture_output=True,
        text=True,
    )

    return float(result.stdout.strip())


def validate_case(case):
    python_price = calculate_bond_price(**case)
    cpp_price = run_cpp_engine(case)

    difference = abs(python_price - cpp_price)

    passed = difference <= TOLERANCE

    print(
        f"{case['yield_convention']:9} | "
        f"{case['day_count']:14} | "
        f"{case['payment_frequency']:2} | "
        f"{case['annual_yield']:7.2%} | "
        f"{cpp_price:16.10f} | "
        f"{python_price:16.10f} | "
        f"{difference:.3e} | "
        f"{'PASS' if passed else 'FAIL'}"
    )

    return passed


if __name__ == "__main__":
    common = {
        "face_value": 1000.0,
        "coupon_rate": 0.08,
        "payment_frequency": 2,
        "issue_date": "2026-01-01",
        "maturity_date": "2028-01-01",
    }

    test_cases = [
        {
            **common,
            "annual_yield": 0.05,
            "day_count": "actual365fixed",
            "yield_convention": "effective",
        },
        {
            **common,
            "annual_yield": 0.10,
            "day_count": "actual365fixed",
            "yield_convention": "effective",
        },
        {
            **common,
            "annual_yield": 0.15,
            "day_count": "actual365fixed",
            "yield_convention": "effective",
        },
        {
            **common,
            "annual_yield": 0.10,
            "day_count": "actual365fixed",
            "yield_convention": "nominal",
        },
        {
            **common,
            "annual_yield": 0.10,
            "day_count": "actual360",
            "yield_convention": "effective",
        },
                {
            "face_value": 1000.0,
            "coupon_rate": 0.06,
            "payment_frequency": 4,
            "annual_yield": 0.07,
            "issue_date": "2026-01-01",
            "maturity_date": "2027-01-01",
            "day_count": "actual365fixed",
            "yield_convention": "effective",
        },
        {
            "face_value": 1000.0,
            "coupon_rate": 0.06,
            "payment_frequency": 12,
            "annual_yield": 0.07,
            "issue_date": "2026-01-01",
            "maturity_date": "2027-01-01",
            "day_count": "actual360",
            "yield_convention": "nominal",
        },
        {
            "face_value": 1000.0,
            "coupon_rate": 0.08,
            "payment_frequency": 2,
            "annual_yield": 0.09,
            "issue_date": "2024-01-31",
            "maturity_date": "2025-01-31",
            "day_count": "actual365fixed",
            "yield_convention": "effective",
        },
    ]

    print(
        "Convention | Day Count      | Freq | Yield   | "
        "C++ Price        | Python Price     | Difference | Result"
    )
    print("-" * 115)

    results = [validate_case(case) for case in test_cases]

    passed = sum(results)
    total = len(results)

    print("-" * 115)
    print(f"Validation result: {passed}/{total} passed")

    if passed != total:
        raise SystemExit(1)

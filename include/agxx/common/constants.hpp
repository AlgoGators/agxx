#pragma once

#include "agxx/common/types.hpp"

#include <algorithm>
#include <cmath>
#include <limits>
#include <numbers>

namespace agxx::common {

inline constexpr Real pi = std::numbers::pi_v<Real>;
inline constexpr Real e = std::numbers::e_v<Real>;
inline constexpr Real sqrt2 = std::numbers::sqrt2_v<Real>;
inline constexpr Real trading_days_per_year = 252.0;
inline constexpr Real nan = std::numeric_limits<Real>::quiet_NaN();

[[nodiscard]] inline bool is_finite(Real value) noexcept {
    return std::isfinite(value);
}

[[nodiscard]] inline bool approx_equal(Real a, Real b, Real abs_tol = 1e-12,
                                       Real rel_tol = 1e-9) noexcept {
    if (abs_tol < 0.0 || rel_tol < 0.0 || std::isnan(abs_tol) || std::isnan(rel_tol)) {
        return false;
    }
    if (std::isnan(a) || std::isnan(b)) {
        return false;
    }
    if (a == b) {
        return true;
    }
    if (!std::isfinite(a) || !std::isfinite(b)) {
        return false;
    }
    const Real diff = std::abs(a - b);
    const Real scale = std::max(std::abs(a), std::abs(b));
    return diff <= std::max(abs_tol, rel_tol * scale);
}

} // namespace agxx::common

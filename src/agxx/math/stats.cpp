#include "agxx/math/stats.hpp"

#include "agxx/common/constants.hpp"

#include <algorithm>
#include <cmath>

namespace agxx::math {

namespace {

constexpr common::Error kEmptyInput{common::ErrorCode::empty_input, "input must not be empty"};
constexpr common::Error kSizeMismatch{common::ErrorCode::size_mismatch,
                                      "inputs must have the same length"};
constexpr common::Error kInsufficientData{common::ErrorCode::insufficient_data,
                                          "input length must be greater than ddof"};

common::Expected<void> validate_paired(std::span<const double> x, std::span<const double> y,
                                       std::size_t ddof) {
    if (x.size() != y.size()) {
        return std::unexpected(kSizeMismatch);
    }
    if (x.empty()) {
        return std::unexpected(kEmptyInput);
    }
    if (x.size() <= ddof) {
        return std::unexpected(kInsufficientData);
    }
    return {};
}

double unchecked_mean(std::span<const double> x) noexcept {
    double sum = 0.0;
    for (double value : x) {
        sum += value;
    }
    return sum / static_cast<double>(x.size());
}

} // namespace

common::Expected<double> mean(std::span<const double> x) {
    if (x.empty()) {
        return std::unexpected(kEmptyInput);
    }
    return unchecked_mean(x);
}

common::Expected<double> variance(std::span<const double> x, std::size_t ddof) {
    if (x.empty()) {
        return std::unexpected(kEmptyInput);
    }
    if (x.size() <= ddof) {
        return std::unexpected(kInsufficientData);
    }
    double mean_val = 0.0;
    double m2 = 0.0;
    std::size_t count = 0;
    for (double value : x) {
        ++count;
        const double delta = value - mean_val;
        mean_val += delta / static_cast<double>(count);
        const double delta2 = value - mean_val;
        m2 += delta * delta2;
    }
    return m2 / static_cast<double>(x.size() - ddof);
}

common::Expected<double> stddev(std::span<const double> x, std::size_t ddof) {
    const auto var = variance(x, ddof);
    if (!var) {
        return std::unexpected(var.error());
    }
    return std::sqrt(*var);
}

common::Expected<double> covariance(std::span<const double> x, std::span<const double> y,
                                    std::size_t ddof) {
    if (const auto valid = validate_paired(x, y, ddof); !valid) {
        return std::unexpected(valid.error());
    }
    const double mx = unchecked_mean(x);
    const double my = unchecked_mean(y);
    double sum = 0.0;
    for (std::size_t i = 0; i < x.size(); ++i) {
        sum += (x[i] - mx) * (y[i] - my);
    }
    return sum / static_cast<double>(x.size() - ddof);
}

common::Expected<double> correlation(std::span<const double> x, std::span<const double> y,
                                     std::size_t ddof) {
    if (const auto valid = validate_paired(x, y, ddof); !valid) {
        return std::unexpected(valid.error());
    }
    const double mx = unchecked_mean(x);
    const double my = unchecked_mean(y);
    double max_dx = 0.0;
    double max_dy = 0.0;
    for (std::size_t i = 0; i < x.size(); ++i) {
        const double dx = x[i] - mx;
        const double dy = y[i] - my;
        if (std::isnan(dx) || std::isnan(dy)) {
            return common::nan;
        }
        max_dx = std::max(max_dx, std::abs(dx));
        max_dy = std::max(max_dy, std::abs(dy));
    }
    if (max_dx == 0.0 || max_dy == 0.0 || std::isinf(max_dx) || std::isinf(max_dy)) {
        return common::nan;
    }
    double sxx = 0.0;
    double syy = 0.0;
    double sxy = 0.0;
    for (std::size_t i = 0; i < x.size(); ++i) {
        const double nx = (x[i] - mx) / max_dx;
        const double ny = (y[i] - my) / max_dy;
        sxx += nx * nx;
        syy += ny * ny;
        sxy += nx * ny;
    }
    const double r = sxy / (std::sqrt(sxx) * std::sqrt(syy));
    if (std::isnan(r)) {
        return common::nan;
    }
    return std::clamp(r, -1.0, 1.0);
}

common::Expected<double> min(std::span<const double> x) {
    const auto result = minmax(x);
    if (!result) {
        return std::unexpected(result.error());
    }
    return result->first;
}

common::Expected<double> max(std::span<const double> x) {
    const auto result = minmax(x);
    if (!result) {
        return std::unexpected(result.error());
    }
    return result->second;
}

common::Expected<std::pair<double, double>> minmax(std::span<const double> x) {
    if (x.empty()) {
        return std::unexpected(kEmptyInput);
    }
    if (std::isnan(x[0])) {
        return std::pair<double, double>{common::nan, common::nan};
    }
    double lo = x[0];
    double hi = x[0];
    for (std::size_t i = 1; i < x.size(); ++i) {
        const double value = x[i];
        if (std::isnan(value)) {
            return std::pair<double, double>{common::nan, common::nan};
        }
        if (value < lo) {
            lo = value;
        } else if (value > hi) {
            hi = value;
        }
    }
    return std::pair<double, double>{lo, hi};
}

} // namespace agxx::math

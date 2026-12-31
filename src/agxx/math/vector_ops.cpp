#include "agxx/math/vector_ops.hpp"

#include "agxx/common/constants.hpp"

#include <cmath>
#include <cstddef>
#include <limits>

namespace agxx::math {

namespace {

constexpr common::Error kSizeMismatch{common::ErrorCode::size_mismatch,
                                      "inputs must have the same length"};

}

common::Expected<double> dot(std::span<const double> x, std::span<const double> y) {
    if (x.size() != y.size()) {
        return std::unexpected(kSizeMismatch);
    }
    double sum = 0.0;
    for (std::size_t i = 0; i < x.size(); ++i) {
        sum += x[i] * y[i];
    }
    return sum;
}

double norm(std::span<const double> x) {
    double max_abs = 0.0;
    bool has_nan = false;
    for (double value : x) {
        if (std::isnan(value)) {
            has_nan = true;
            continue;
        }
        const double abs_val = std::abs(value);
        if (abs_val > max_abs) {
            max_abs = abs_val;
        }
    }
    if (has_nan) {
        return common::nan;
    }
    if (std::isinf(max_abs)) {
        return std::numeric_limits<double>::infinity();
    }
    if (max_abs == 0.0) {
        return 0.0;
    }
    double sum_sq = 0.0;
    for (double value : x) {
        const double scaled = value / max_abs;
        sum_sq += scaled * scaled;
    }
    return max_abs * std::sqrt(sum_sq);
}

common::Expected<std::vector<double>> add(std::span<const double> x, std::span<const double> y) {
    if (x.size() != y.size()) {
        return std::unexpected(kSizeMismatch);
    }
    std::vector<double> result(x.size());
    for (std::size_t i = 0; i < x.size(); ++i) {
        result[i] = x[i] + y[i];
    }
    return result;
}

common::Expected<std::vector<double>> subtract(std::span<const double> x,
                                               std::span<const double> y) {
    if (x.size() != y.size()) {
        return std::unexpected(kSizeMismatch);
    }
    std::vector<double> result(x.size());
    for (std::size_t i = 0; i < x.size(); ++i) {
        result[i] = x[i] - y[i];
    }
    return result;
}

std::vector<double> scale(std::span<const double> x, double scalar) {
    std::vector<double> result(x.size());
    for (std::size_t i = 0; i < x.size(); ++i) {
        result[i] = x[i] * scalar;
    }
    return result;
}

common::Expected<std::vector<double>> multiply(std::span<const double> x,
                                               std::span<const double> y) {
    if (x.size() != y.size()) {
        return std::unexpected(kSizeMismatch);
    }
    std::vector<double> result(x.size());
    for (std::size_t i = 0; i < x.size(); ++i) {
        result[i] = x[i] * y[i];
    }
    return result;
}

} // namespace agxx::math

#include "agxx/data/transforms.hpp"

#include "agxx/common/constants.hpp"
#include "agxx/math/stats.hpp"

#include <expected>

namespace agxx::data {

std::vector<double> first_diff(std::span<const double> x) {
    if (x.empty()) {
        return {};
    }
    std::vector<double> out(x.size(), common::nan);
    for (std::size_t i = 1; i < x.size(); ++i) {
        out[i] = x[i] - x[i - 1];
    }
    return out;
}

common::Expected<std::vector<double>> pct_change(std::span<const double> x) {
    if (x.empty()) {
        return std::vector<double>{};
    }
    std::vector<double> out(x.size(), common::nan);
    for (std::size_t i = 1; i < x.size(); ++i) {
        if (x[i - 1] == 0.0) {
            return std::unexpected(
                common::Error{common::ErrorCode::domain_error, "pct_change division by zero"});
        }
        out[i] = (x[i] - x[i - 1]) / x[i - 1];
    }
    return out;
}

common::Expected<std::vector<double>> min_max_normalize(std::span<const double> x) {
    const auto bounds = math::minmax(x);
    if (!bounds) {
        return std::unexpected(bounds.error());
    }
    const auto [min_val, max_val] = *bounds;
    if (max_val == min_val) {
        return std::vector<double>(x.size(), common::nan);
    }
    const double range = max_val - min_val;
    std::vector<double> out(x.size(), common::nan);
    for (std::size_t i = 0; i < x.size(); ++i) {
        out[i] = (x[i] - min_val) / range;
    }
    return out;
}

common::Expected<std::vector<double>> z_score(std::span<const double> x, std::size_t ddof) {
    if (x.empty()) {
        return std::unexpected(
            common::Error{common::ErrorCode::empty_input, "z_score requires non-empty input"});
    }
    if (x.size() <= ddof) {
        return std::unexpected(common::Error{common::ErrorCode::insufficient_data,
                                             "z_score requires x.size() > ddof"});
    }
    const auto mu = math::mean(x);
    if (!mu) {
        return std::unexpected(mu.error());
    }
    const auto sd = math::stddev(x, ddof);
    if (!sd) {
        return std::unexpected(sd.error());
    }
    if (*sd == 0.0) {
        return std::vector<double>(x.size(), common::nan);
    }
    std::vector<double> out(x.size(), common::nan);
    for (std::size_t i = 0; i < x.size(); ++i) {
        out[i] = (x[i] - *mu) / *sd;
    }
    return out;
}

} // namespace agxx::data

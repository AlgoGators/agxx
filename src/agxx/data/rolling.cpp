#include "agxx/data/rolling.hpp"

#include "agxx/common/constants.hpp"
#include "agxx/math/stats.hpp"

#include <expected>

namespace agxx::data {

common::Expected<std::vector<std::span<const double>>> rolling_windows(std::span<const double> x,
                                                                       std::size_t window) {
    if (window == 0) {
        return std::unexpected(
            common::Error{common::ErrorCode::invalid_window, "window must be greater than zero"});
    }
    std::vector<std::span<const double>> out;
    if (window > x.size()) {
        return out;
    }
    const std::size_t count = x.size() - window + 1;
    out.reserve(count);
    for (std::size_t i = 0; i < count; ++i) {
        out.push_back(x.subspan(i, window));
    }
    return out;
}

common::Expected<std::vector<double>> rolling_mean(std::span<const double> x, std::size_t window) {
    if (window == 0) {
        return std::unexpected(
            common::Error{common::ErrorCode::invalid_window, "window must be greater than zero"});
    }
    std::vector<double> out(x.size(), common::nan);
    if (window > x.size()) {
        return out;
    }
    for (std::size_t i = window - 1; i < x.size(); ++i) {
        const auto m = math::mean(x.subspan(i + 1 - window, window));
        if (!m) {
            return std::unexpected(m.error());
        }
        out[i] = *m;
    }
    return out;
}

common::Expected<std::vector<double>> rolling_z_score(std::span<const double> x, std::size_t window,
                                                      std::size_t ddof) {
    if (window == 0 || window <= ddof) {
        return std::unexpected(common::Error{
            common::ErrorCode::invalid_window,
            "window must be greater than zero and ddof",
        });
    }
    std::vector<double> out(x.size(), common::nan);
    if (window > x.size()) {
        return out;
    }
    for (std::size_t i = window - 1; i < x.size(); ++i) {
        const auto win = x.subspan(i + 1 - window, window);
        const auto mu = math::mean(win);
        if (!mu) {
            return std::unexpected(mu.error());
        }
        const auto sd = math::stddev(win, ddof);
        if (!sd) {
            return std::unexpected(sd.error());
        }
        if (*sd != 0.0) {
            out[i] = (x[i] - *mu) / *sd;
        }
    }
    return out;
}

} // namespace agxx::data

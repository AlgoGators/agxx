#include "agxx/strategies/strategies.hpp"

#include "agxx/data/rolling.hpp"
#include "agxx/indicators/sma.hpp"

#include <cmath>
#include <limits>

namespace agxx::strategies {

namespace {

constexpr double kNaN = std::numeric_limits<double>::quiet_NaN();

}

common::Expected<std::vector<signals::Signal>> ma_crossover_signals(std::span<const double> prices,
                                                                    std::size_t fast_period,
                                                                    std::size_t slow_period) {
    if (fast_period == 0 || fast_period >= slow_period) {
        return std::unexpected(common::Error{common::ErrorCode::invalid_period,
                                             "require 0 < fast_period < slow_period"});
    }

    const auto fast = indicators::sma(prices, fast_period);
    if (!fast) {
        return std::unexpected(fast.error());
    }
    const auto slow = indicators::sma(prices, slow_period);
    if (!slow) {
        return std::unexpected(slow.error());
    }
    return signals::crossover(*fast, *slow);
}

common::Expected<std::vector<signals::Signal>>
momentum_signals(std::span<const double> prices, std::size_t lookback, double threshold) {
    if (lookback == 0) {
        return std::unexpected(
            common::Error{common::ErrorCode::invalid_period, "lookback must be greater than zero"});
    }
    if (std::isnan(threshold) || threshold < 0.0) {
        return std::unexpected(common::Error{common::ErrorCode::invalid_argument,
                                             "threshold must be non-negative and not NaN"});
    }

    std::vector<double> mom(prices.size(), kNaN);
    for (std::size_t i = lookback; i < prices.size(); ++i) {
        const double base = prices[i - lookback];
        if (base == 0.0) {
            return std::unexpected(
                common::Error{common::ErrorCode::domain_error, "lookback base price is zero"});
        }
        mom[i] = (prices[i] - base) / base;
    }
    return signals::sign_signal(mom, threshold);
}

common::Expected<std::vector<signals::Signal>>
mean_reversion_signals(std::span<const double> prices, std::size_t window, double entry_z) {
    if (window < 2) {
        return std::unexpected(
            common::Error{common::ErrorCode::invalid_window, "window must be at least 2"});
    }
    if (std::isnan(entry_z) || entry_z <= 0.0) {
        return std::unexpected(common::Error{common::ErrorCode::invalid_argument,
                                             "entry_z must be strictly positive and not NaN"});
    }

    const auto z = data::rolling_z_score(prices, window);
    if (!z) {
        return std::unexpected(z.error());
    }

    std::vector<signals::Signal> out(z->size(), signals::Signal::none);
    for (std::size_t i = 0; i < z->size(); ++i) {
        const double val = (*z)[i];
        if (val < -entry_z) {
            out[i] = signals::Signal::buy;
        } else if (val > entry_z) {
            out[i] = signals::Signal::sell;
        }
    }
    return out;
}

} // namespace agxx::strategies

#include "agxx/signals/signals.hpp"

#include <cmath>

namespace agxx::signals {

std::vector<Signal> threshold_crossing(std::span<const double> series, double threshold) {
    std::vector<Signal> out(series.size(), Signal::none);
    if (series.size() < 2 || std::isnan(threshold)) {
        return out;
    }

    for (std::size_t i = 1; i < series.size(); ++i) {
        const double prev = series[i - 1];
        const double curr = series[i];
        if (std::isnan(prev) || std::isnan(curr)) {
            continue;
        }
        if (prev <= threshold && curr > threshold) {
            out[i] = Signal::buy;
        } else if (prev >= threshold && curr < threshold) {
            out[i] = Signal::sell;
        }
    }
    return out;
}

common::Expected<std::vector<Signal>> crossover(std::span<const double> fast,
                                                std::span<const double> slow) {
    if (fast.size() != slow.size()) {
        return std::unexpected(common::Error{common::ErrorCode::size_mismatch,
                                             "fast and slow series must have the same length"});
    }

    std::vector<Signal> out(fast.size(), Signal::none);
    for (std::size_t i = 1; i < fast.size(); ++i) {
        const double prev_fast = fast[i - 1];
        const double prev_slow = slow[i - 1];
        const double curr_fast = fast[i];
        const double curr_slow = slow[i];
        if (std::isnan(prev_fast) || std::isnan(prev_slow) || std::isnan(curr_fast) ||
            std::isnan(curr_slow)) {
            continue;
        }
        if (prev_fast <= prev_slow && curr_fast > curr_slow) {
            out[i] = Signal::buy;
        } else if (prev_fast >= prev_slow && curr_fast < curr_slow) {
            out[i] = Signal::sell;
        }
    }
    return out;
}

common::Expected<std::vector<Signal>> sign_signal(std::span<const double> series, double deadzone) {
    if (std::isnan(deadzone) || deadzone < 0.0) {
        return std::unexpected(common::Error{common::ErrorCode::invalid_argument,
                                             "deadzone must be non-negative and not NaN"});
    }

    std::vector<Signal> out(series.size(), Signal::none);
    for (std::size_t i = 0; i < series.size(); ++i) {
        const double x = series[i];
        if (x > deadzone) {
            out[i] = Signal::buy;
        } else if (x < -deadzone) {
            out[i] = Signal::sell;
        }
    }
    return out;
}

} // namespace agxx::signals

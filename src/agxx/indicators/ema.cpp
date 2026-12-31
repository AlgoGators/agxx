#include "agxx/indicators/ema.hpp"

#include "agxx/common/constants.hpp"
#include "agxx/math/stats.hpp"

#include <expected>

namespace agxx::indicators {

common::Expected<std::vector<double>> ema(std::span<const double> x, std::size_t period) {
    if (period == 0) {
        return std::unexpected(
            common::Error{common::ErrorCode::invalid_period, "period must be greater than zero"});
    }
    std::vector<double> out(x.size(), common::nan);
    if (period > x.size()) {
        return out;
    }
    const auto seed = math::mean(x.subspan(0, period));
    if (!seed) {
        return std::unexpected(seed.error());
    }
    const double alpha = 2.0 / (static_cast<double>(period) + 1.0);
    double prev = *seed;
    out[period - 1] = prev;
    for (std::size_t i = period; i < x.size(); ++i) {
        prev = alpha * x[i] + (1.0 - alpha) * prev;
        out[i] = prev;
    }
    return out;
}

Ema::Ema(double alpha, std::size_t seed_count) : alpha_(alpha), seed_count_(seed_count) {}

common::Expected<Ema> Ema::create(std::size_t period) {
    if (period == 0) {
        return std::unexpected(
            common::Error{common::ErrorCode::invalid_period, "period must be greater than zero"});
    }
    return Ema(2.0 / (static_cast<double>(period) + 1.0), period);
}

common::Expected<Ema> Ema::from_alpha(double alpha) {
    if (!(alpha > 0.0 && alpha <= 1.0)) {
        return std::unexpected(
            common::Error{common::ErrorCode::invalid_argument, "alpha must be in (0, 1]"});
    }
    return Ema(alpha, 1);
}

std::optional<double> Ema::update(double value) noexcept {
    if (!current_.has_value()) {
        seed_sum_ += value;
        ++seen_;
        if (seen_ == seed_count_) {
            current_ = (seed_count_ == 1) ? value : seed_sum_ / static_cast<double>(seed_count_);
        }
        return current_;
    }
    current_ = alpha_ * value + (1.0 - alpha_) * (*current_);
    return current_;
}

std::optional<double> Ema::value() const noexcept {
    return current_;
}

bool Ema::ready() const noexcept {
    return current_.has_value();
}

double Ema::alpha() const noexcept {
    return alpha_;
}

void Ema::reset() noexcept {
    seen_ = 0;
    seed_sum_ = 0.0;
    current_.reset();
}

} // namespace agxx::indicators

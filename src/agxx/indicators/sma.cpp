#include "agxx/indicators/sma.hpp"

#include "agxx/common/constants.hpp"
#include "agxx/math/stats.hpp"

#include <algorithm>
#include <expected>

namespace agxx::indicators {

common::Expected<std::vector<double>> sma(std::span<const double> x, std::size_t period) {
    if (period == 0) {
        return std::unexpected(
            common::Error{common::ErrorCode::invalid_period, "period must be greater than zero"});
    }
    std::vector<double> out(x.size(), common::nan);
    if (period > x.size()) {
        return out;
    }
    for (std::size_t i = period - 1; i < x.size(); ++i) {
        const auto m = math::mean(x.subspan(i + 1 - period, period));
        if (!m) {
            return std::unexpected(m.error());
        }
        out[i] = *m;
    }
    return out;
}

Sma::Sma(std::size_t period) : period_(period), buffer_(period, 0.0) {}

common::Expected<Sma> Sma::create(std::size_t period) {
    if (period == 0) {
        return std::unexpected(
            common::Error{common::ErrorCode::invalid_period, "period must be greater than zero"});
    }
    return Sma(period);
}

std::optional<double> Sma::update(double value) noexcept {
    if (count_ == period_) {
        sum_ -= buffer_[head_];
    } else {
        ++count_;
    }
    buffer_[head_] = value;
    sum_ += value;
    head_ = (head_ + 1 == period_) ? 0 : head_ + 1;
    if (count_ == period_) {
        current_ = sum_ / static_cast<double>(period_);
    }
    return current_;
}

std::optional<double> Sma::value() const noexcept {
    return current_;
}

bool Sma::ready() const noexcept {
    return current_.has_value();
}

std::size_t Sma::period() const noexcept {
    return period_;
}

void Sma::reset() noexcept {
    std::fill(buffer_.begin(), buffer_.end(), 0.0);
    head_ = 0;
    count_ = 0;
    sum_ = 0.0;
    current_.reset();
}

} // namespace agxx::indicators

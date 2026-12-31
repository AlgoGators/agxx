#include "agxx/indicators/rsi.hpp"

#include "agxx/common/constants.hpp"

#include <cmath>
#include <expected>

namespace agxx::indicators {

namespace {

double rsi_from_avgs(double avg_gain, double avg_loss) noexcept {
    if (std::isnan(avg_gain) || std::isnan(avg_loss)) {
        return common::nan;
    }
    if (avg_gain == 0.0 && avg_loss == 0.0) {
        return 50.0;
    }
    if (avg_loss == 0.0) {
        return 100.0;
    }
    if (avg_gain == 0.0) {
        return 0.0;
    }
    return 100.0 - 100.0 / (1.0 + avg_gain / avg_loss);
}

std::pair<double, double> split_delta(double delta) noexcept {
    if (std::isnan(delta)) {
        return {common::nan, common::nan};
    }
    return delta > 0.0 ? std::pair{delta, 0.0} : std::pair{0.0, -delta};
}

} // namespace

common::Expected<std::vector<double>> rsi(std::span<const double> prices, std::size_t period) {
    if (period == 0) {
        return std::unexpected(
            common::Error{common::ErrorCode::invalid_period, "period must be greater than zero"});
    }
    std::vector<double> out(prices.size(), common::nan);
    if (prices.size() <= period) {
        return out;
    }
    const double p = static_cast<double>(period);
    double gain_sum = 0.0;
    double loss_sum = 0.0;
    for (std::size_t i = 1; i <= period; ++i) {
        const auto [gain, loss] = split_delta(prices[i] - prices[i - 1]);
        gain_sum += gain;
        loss_sum += loss;
    }
    double avg_gain = gain_sum / p;
    double avg_loss = loss_sum / p;
    out[period] = rsi_from_avgs(avg_gain, avg_loss);

    for (std::size_t i = period + 1; i < prices.size(); ++i) {
        const auto [gain, loss] = split_delta(prices[i] - prices[i - 1]);
        avg_gain = (avg_gain * (p - 1.0) + gain) / p;
        avg_loss = (avg_loss * (p - 1.0) + loss) / p;
        out[i] = rsi_from_avgs(avg_gain, avg_loss);
    }
    return out;
}

Rsi::Rsi(std::size_t period) : period_(period) {}

common::Expected<Rsi> Rsi::create(std::size_t period) {
    if (period == 0) {
        return std::unexpected(
            common::Error{common::ErrorCode::invalid_period, "period must be greater than zero"});
    }
    return Rsi(period);
}

std::optional<double> Rsi::update(double price) noexcept {
    if (!prev_price_.has_value()) {
        prev_price_ = price;
        return current_;
    }
    const auto [gain, loss] = split_delta(price - *prev_price_);
    prev_price_ = price;
    const double p = static_cast<double>(period_);

    if (change_count_ < period_) {
        gain_sum_ += gain;
        loss_sum_ += loss;
        ++change_count_;
        if (change_count_ == period_) {
            avg_gain_ = gain_sum_ / p;
            avg_loss_ = loss_sum_ / p;
            current_ = rsi_from_avgs(avg_gain_, avg_loss_);
        }
        return current_;
    }

    avg_gain_ = (avg_gain_ * (p - 1.0) + gain) / p;
    avg_loss_ = (avg_loss_ * (p - 1.0) + loss) / p;
    current_ = rsi_from_avgs(avg_gain_, avg_loss_);
    return current_;
}

std::optional<double> Rsi::value() const noexcept {
    return current_;
}

bool Rsi::ready() const noexcept {
    return current_.has_value();
}

std::size_t Rsi::period() const noexcept {
    return period_;
}

void Rsi::reset() noexcept {
    prev_price_.reset();
    change_count_ = 0;
    gain_sum_ = 0.0;
    loss_sum_ = 0.0;
    avg_gain_ = 0.0;
    avg_loss_ = 0.0;
    current_.reset();
}

} // namespace agxx::indicators

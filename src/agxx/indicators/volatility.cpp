#include "agxx/indicators/volatility.hpp"

#include "agxx/common/constants.hpp"
#include "agxx/math/stats.hpp"

#include <algorithm>
#include <expected>

namespace agxx::indicators {

common::Expected<std::vector<double>> rolling_volatility(std::span<const double> x,
                                                         std::size_t window, std::size_t ddof) {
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
        const auto sd = math::stddev(x.subspan(i + 1 - window, window), ddof);
        if (!sd) {
            return std::unexpected(sd.error());
        }
        out[i] = *sd;
    }
    return out;
}

RollingVolatility::RollingVolatility(std::size_t window, std::size_t ddof)
    : window_(window), ddof_(ddof), buffer_(window, 0.0), scratch_(window, 0.0) {}

common::Expected<RollingVolatility> RollingVolatility::create(std::size_t window,
                                                              std::size_t ddof) {
    if (window == 0 || window <= ddof) {
        return std::unexpected(common::Error{
            common::ErrorCode::invalid_window,
            "window must be greater than zero and ddof",
        });
    }
    return RollingVolatility(window, ddof);
}

std::optional<double> RollingVolatility::update(double value) noexcept {
    buffer_[head_] = value;
    head_ = (head_ + 1 == window_) ? 0 : head_ + 1;
    if (count_ < window_) {
        ++count_;
    }
    if (count_ < window_) {
        return current_;
    }
    for (std::size_t i = 0; i < window_; ++i) {
        const std::size_t idx = (head_ + i < window_) ? head_ + i : head_ + i - window_;
        scratch_[i] = buffer_[idx];
    }
    const auto sd = math::stddev(scratch_, ddof_);
    if (sd) {
        current_ = *sd;
    }
    return current_;
}

std::optional<double> RollingVolatility::value() const noexcept {
    return current_;
}

bool RollingVolatility::ready() const noexcept {
    return current_.has_value();
}

std::size_t RollingVolatility::window() const noexcept {
    return window_;
}

std::size_t RollingVolatility::ddof() const noexcept {
    return ddof_;
}

void RollingVolatility::reset() noexcept {
    std::fill(buffer_.begin(), buffer_.end(), 0.0);
    std::fill(scratch_.begin(), scratch_.end(), 0.0);
    head_ = 0;
    count_ = 0;
    current_.reset();
}

} // namespace agxx::indicators

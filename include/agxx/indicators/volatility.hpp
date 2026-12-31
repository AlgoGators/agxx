#pragma once

#include "agxx/common/error.hpp"

#include <cstddef>
#include <optional>
#include <span>
#include <vector>

namespace agxx::indicators {

common::Expected<std::vector<double>> rolling_volatility(std::span<const double> x,
                                                         std::size_t window, std::size_t ddof = 1);
class RollingVolatility {
  public:
    static common::Expected<RollingVolatility> create(std::size_t window, std::size_t ddof = 1);

    std::optional<double> update(double value) noexcept;
    std::optional<double> value() const noexcept;
    bool ready() const noexcept;
    std::size_t window() const noexcept;
    std::size_t ddof() const noexcept;
    void reset() noexcept;

  private:
    RollingVolatility(std::size_t window, std::size_t ddof);

    std::size_t window_;
    std::size_t ddof_;
    std::vector<double> buffer_;
    std::vector<double> scratch_;
    std::size_t head_ = 0;
    std::size_t count_ = 0;
    std::optional<double> current_;
};

} // namespace agxx::indicators

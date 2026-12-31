#pragma once

#include "agxx/common/error.hpp"

#include <cstddef>
#include <optional>
#include <span>
#include <vector>

namespace agxx::indicators {

common::Expected<std::vector<double>> sma(std::span<const double> x, std::size_t period);
class Sma {
  public:
    static common::Expected<Sma> create(std::size_t period);
    std::optional<double> update(double value) noexcept;

    std::optional<double> value() const noexcept;
    bool ready() const noexcept;
    std::size_t period() const noexcept;
    void reset() noexcept;

  private:
    explicit Sma(std::size_t period);

    std::size_t period_;
    std::vector<double> buffer_;
    std::size_t head_ = 0;
    std::size_t count_ = 0;
    double sum_ = 0.0;
    std::optional<double> current_;
};

} // namespace agxx::indicators

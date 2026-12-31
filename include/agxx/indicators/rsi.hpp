#pragma once

#include "agxx/common/error.hpp"

#include <cstddef>
#include <optional>
#include <span>
#include <vector>

namespace agxx::indicators {

common::Expected<std::vector<double>> rsi(std::span<const double> prices, std::size_t period);
class Rsi {
  public:
    static common::Expected<Rsi> create(std::size_t period);

    std::optional<double> update(double price) noexcept;
    std::optional<double> value() const noexcept;
    bool ready() const noexcept;
    std::size_t period() const noexcept;
    void reset() noexcept;

  private:
    explicit Rsi(std::size_t period);

    std::size_t period_;
    std::optional<double> prev_price_;
    std::size_t change_count_ = 0;
    double gain_sum_ = 0.0;
    double loss_sum_ = 0.0;
    double avg_gain_ = 0.0;
    double avg_loss_ = 0.0;
    std::optional<double> current_;
};

} // namespace agxx::indicators

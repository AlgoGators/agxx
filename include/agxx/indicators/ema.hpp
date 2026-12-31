#pragma once

#include "agxx/common/error.hpp"

#include <cstddef>
#include <optional>
#include <span>
#include <vector>

namespace agxx::indicators {

common::Expected<std::vector<double>> ema(std::span<const double> x, std::size_t period);
class Ema {
  public:
    static common::Expected<Ema> create(std::size_t period);
    static common::Expected<Ema> from_alpha(double alpha);

    std::optional<double> update(double value) noexcept;
    std::optional<double> value() const noexcept;
    bool ready() const noexcept;
    double alpha() const noexcept;
    void reset() noexcept;

  private:
    Ema(double alpha, std::size_t seed_count);

    double alpha_;
    std::size_t seed_count_;
    std::size_t seen_ = 0;
    double seed_sum_ = 0.0;
    std::optional<double> current_;
};

} // namespace agxx::indicators

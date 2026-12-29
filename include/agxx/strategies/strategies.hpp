#pragma once

#include "agxx/common/error.hpp"
#include "agxx/signals/signals.hpp"

#include <cstddef>
#include <span>
#include <vector>

namespace agxx::strategies {
[[nodiscard]] common::Expected<std::vector<signals::Signal>>
ma_crossover_signals(std::span<const double> prices, std::size_t fast_period,
                     std::size_t slow_period);
[[nodiscard]] common::Expected<std::vector<signals::Signal>>
momentum_signals(std::span<const double> prices, std::size_t lookback, double threshold = 0.0);
[[nodiscard]] common::Expected<std::vector<signals::Signal>>
mean_reversion_signals(std::span<const double> prices, std::size_t window, double entry_z = 2.0);

} // namespace agxx::strategies

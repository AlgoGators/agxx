#pragma once

#include "agxx/common/error.hpp"

#include <cstdint>
#include <span>
#include <vector>

namespace agxx::signals {

enum class Signal : std::int8_t {
    sell = -1,
    none = 0,
    buy = 1,
};

[[nodiscard]] std::vector<Signal> threshold_crossing(std::span<const double> series,
                                                     double threshold);
[[nodiscard]] common::Expected<std::vector<Signal>> crossover(std::span<const double> fast,
                                                              std::span<const double> slow);
[[nodiscard]] common::Expected<std::vector<Signal>> sign_signal(std::span<const double> series,
                                                                double deadzone = 0.0);

} // namespace agxx::signals

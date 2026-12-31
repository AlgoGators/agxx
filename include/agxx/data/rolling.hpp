#pragma once

#include "agxx/common/error.hpp"

#include <cstddef>
#include <span>
#include <vector>

namespace agxx::data {

common::Expected<std::vector<std::span<const double>>> rolling_windows(std::span<const double> x,
                                                                       std::size_t window);
common::Expected<std::vector<double>> rolling_mean(std::span<const double> x, std::size_t window);
common::Expected<std::vector<double>> rolling_z_score(std::span<const double> x, std::size_t window,
                                                      std::size_t ddof = 1);

} // namespace agxx::data

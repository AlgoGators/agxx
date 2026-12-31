#pragma once

#include "agxx/common/error.hpp"

#include <cstddef>
#include <span>
#include <utility>

namespace agxx::math {

[[nodiscard]] common::Expected<double> mean(std::span<const double> x);
[[nodiscard]] common::Expected<double> variance(std::span<const double> x, std::size_t ddof = 1);
[[nodiscard]] common::Expected<double> stddev(std::span<const double> x, std::size_t ddof = 1);
[[nodiscard]] common::Expected<double> covariance(std::span<const double> x,
                                                  std::span<const double> y, std::size_t ddof = 1);
[[nodiscard]] common::Expected<double> correlation(std::span<const double> x,
                                                   std::span<const double> y, std::size_t ddof = 1);
[[nodiscard]] common::Expected<double> min(std::span<const double> x);
[[nodiscard]] common::Expected<double> max(std::span<const double> x);
[[nodiscard]] common::Expected<std::pair<double, double>> minmax(std::span<const double> x);

} // namespace agxx::math

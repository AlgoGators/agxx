#pragma once

#include "agxx/common/error.hpp"

#include <span>
#include <vector>

namespace agxx::math {

[[nodiscard]] common::Expected<double> dot(std::span<const double> x, std::span<const double> y);
[[nodiscard]] double norm(std::span<const double> x);
[[nodiscard]] common::Expected<std::vector<double>> add(std::span<const double> x,
                                                        std::span<const double> y);
[[nodiscard]] common::Expected<std::vector<double>> subtract(std::span<const double> x,
                                                             std::span<const double> y);
[[nodiscard]] std::vector<double> scale(std::span<const double> x, double scalar);
[[nodiscard]] common::Expected<std::vector<double>> multiply(std::span<const double> x,
                                                             std::span<const double> y);

} // namespace agxx::math

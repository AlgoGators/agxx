#pragma once

#include "agxx/common/error.hpp"

#include <cstddef>
#include <span>
#include <vector>

namespace agxx::data {

std::vector<double> first_diff(std::span<const double> x);
common::Expected<std::vector<double>> pct_change(std::span<const double> x);
common::Expected<std::vector<double>> min_max_normalize(std::span<const double> x);
common::Expected<std::vector<double>> z_score(std::span<const double> x, std::size_t ddof = 1);

} // namespace agxx::data

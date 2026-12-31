#pragma once

#include "agxx/common/error.hpp"

#include <span>
#include <vector>

namespace agxx::finance {
[[nodiscard]] common::Expected<std::vector<double>> simple_returns(std::span<const double> prices);
[[nodiscard]] common::Expected<std::vector<double>> log_returns(std::span<const double> prices);
[[nodiscard]] std::vector<double> cumulative_returns(std::span<const double> returns);

} // namespace agxx::finance

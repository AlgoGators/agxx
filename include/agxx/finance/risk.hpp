#pragma once

#include "agxx/common/error.hpp"

#include <cstddef>
#include <span>

namespace agxx::finance {
[[nodiscard]] common::Expected<double> annualized_volatility(std::span<const double> returns,
                                                             double periods_per_year = 252.0,
                                                             std::size_t ddof = 1);
[[nodiscard]] common::Expected<double> max_drawdown(std::span<const double> equity_curve);
[[nodiscard]] common::Expected<double> sharpe_ratio(std::span<const double> returns,
                                                    double risk_free_rate_per_period = 0.0,
                                                    double periods_per_year = 252.0,
                                                    std::size_t ddof = 1);

} // namespace agxx::finance

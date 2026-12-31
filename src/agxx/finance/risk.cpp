#include "agxx/finance/risk.hpp"

#include "agxx/math/stats.hpp"

#include <cmath>
#include <limits>

namespace agxx::finance {

common::Expected<double> annualized_volatility(std::span<const double> returns,
                                               double periods_per_year, std::size_t ddof) {
    if (std::isnan(periods_per_year) || periods_per_year <= 0.0) {
        return std::unexpected(common::Error{common::ErrorCode::invalid_argument,
                                             "periods_per_year must be positive and not NaN"});
    }

    const auto sd = math::stddev(returns, ddof);
    if (!sd) {
        return std::unexpected(sd.error());
    }
    return *sd * std::sqrt(periods_per_year);
}

common::Expected<double> max_drawdown(std::span<const double> equity_curve) {
    if (equity_curve.empty()) {
        return std::unexpected(
            common::Error{common::ErrorCode::empty_input, "equity_curve must not be empty"});
    }

    double peak = equity_curve[0];
    if (peak <= 0.0) {
        return std::unexpected(common::Error{common::ErrorCode::domain_error,
                                             "equity_curve values must be strictly positive"});
    }

    double max_dd = 0.0;
    for (std::size_t i = 1; i < equity_curve.size(); ++i) {
        const double value = equity_curve[i];
        if (value <= 0.0) {
            return std::unexpected(common::Error{common::ErrorCode::domain_error,
                                                 "equity_curve values must be strictly positive"});
        }
        if (value > peak) {
            peak = value;
        }
        const double dd = (peak - value) / peak;
        if (dd > max_dd) {
            max_dd = dd;
        }
    }
    return max_dd;
}

common::Expected<double> sharpe_ratio(std::span<const double> returns,
                                      double risk_free_rate_per_period, double periods_per_year,
                                      std::size_t ddof) {
    if (std::isnan(periods_per_year) || periods_per_year <= 0.0) {
        return std::unexpected(common::Error{common::ErrorCode::invalid_argument,
                                             "periods_per_year must be positive and not NaN"});
    }
    if (std::isnan(risk_free_rate_per_period)) {
        return std::unexpected(common::Error{common::ErrorCode::invalid_argument,
                                             "risk_free_rate_per_period must not be NaN"});
    }

    const auto sd = math::stddev(returns, ddof);
    if (!sd) {
        return std::unexpected(sd.error());
    }
    if (*sd == 0.0) {
        return std::numeric_limits<double>::quiet_NaN();
    }

    const auto avg = math::mean(returns);
    if (!avg) {
        return std::unexpected(avg.error());
    }
    return ((*avg - risk_free_rate_per_period) / *sd) * std::sqrt(periods_per_year);
}

} // namespace agxx::finance

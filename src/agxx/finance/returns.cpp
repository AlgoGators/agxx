#include "agxx/finance/returns.hpp"

#include <cmath>
#include <limits>

namespace agxx::finance {

namespace {

constexpr double kNaN = std::numeric_limits<double>::quiet_NaN();

}

common::Expected<std::vector<double>> simple_returns(std::span<const double> prices) {
    if (prices.empty()) {
        return std::vector<double>{};
    }

    std::vector<double> out(prices.size(), kNaN);
    for (std::size_t i = 1; i < prices.size(); ++i) {
        const double prev = prices[i - 1];
        if (prev == 0.0) {
            return std::unexpected(
                common::Error{common::ErrorCode::domain_error, "price denominator is zero"});
        }
        out[i] = (prices[i] - prev) / prev;
    }
    return out;
}

common::Expected<std::vector<double>> log_returns(std::span<const double> prices) {
    if (prices.empty()) {
        return std::vector<double>{};
    }
    if (prices[0] <= 0.0) {
        return std::unexpected(common::Error{common::ErrorCode::domain_error,
                                             "log returns require strictly positive prices"});
    }

    std::vector<double> out(prices.size(), kNaN);
    for (std::size_t i = 1; i < prices.size(); ++i) {
        if (prices[i] <= 0.0) {
            return std::unexpected(common::Error{common::ErrorCode::domain_error,
                                                 "log returns require strictly positive prices"});
        }
        out[i] = std::log(prices[i] / prices[i - 1]);
    }
    return out;
}

std::vector<double> cumulative_returns(std::span<const double> returns) {
    std::vector<double> out(returns.size(), kNaN);
    double equity = 1.0;
    for (std::size_t i = 0; i < returns.size(); ++i) {
        const double r = returns[i];
        if (std::isnan(r)) {
            continue;
        }
        equity *= (1.0 + r);
        out[i] = equity - 1.0;
    }
    return out;
}

} // namespace agxx::finance

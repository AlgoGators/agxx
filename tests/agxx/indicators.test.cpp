#include "agxx/indicators/ema.hpp"
#include "agxx/indicators/rsi.hpp"
#include "agxx/indicators/sma.hpp"
#include "agxx/indicators/volatility.hpp"

#include <cmath>
#include <gtest/gtest.h>
#include <limits>
#include <vector>

namespace {

using agxx::common::ErrorCode;

constexpr double kTol = 1e-12;
constexpr double kNaN = std::numeric_limits<double>::quiet_NaN();

TEST(SmaTest, InvalidAndEdgeCases) {
    const auto bad_batch = agxx::indicators::sma({}, 0);
    ASSERT_FALSE(bad_batch.has_value());
    EXPECT_EQ(bad_batch.error().code, ErrorCode::invalid_period);

    const auto bad_inc = agxx::indicators::Sma::create(0);
    ASSERT_FALSE(bad_inc.has_value());
    EXPECT_EQ(bad_inc.error().code, ErrorCode::invalid_period);

    const auto empty = agxx::indicators::sma({}, 3);
    ASSERT_TRUE(empty.has_value());
    EXPECT_TRUE(empty->empty());

    const std::vector<double> x{1.0, 2.0, 3.0};
    const auto too_long = agxx::indicators::sma(x, 4);
    ASSERT_TRUE(too_long.has_value());
    ASSERT_EQ(too_long->size(), x.size());
    for (double v : *too_long) {
        EXPECT_TRUE(std::isnan(v));
    }

    const auto p1 = agxx::indicators::sma(x, 1);
    ASSERT_TRUE(p1.has_value());
    ASSERT_EQ(p1->size(), x.size());
    for (std::size_t i = 0; i < x.size(); ++i) {
        EXPECT_DOUBLE_EQ((*p1)[i], x[i]);
    }
}

TEST(SmaTest, BatchIncrementalAndReset) {
    const std::vector<double> x{1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0};
    const auto batch = agxx::indicators::sma(x, 3);
    ASSERT_TRUE(batch.has_value());
    ASSERT_EQ(batch->size(), x.size());
    EXPECT_TRUE(std::isnan((*batch)[0]));
    EXPECT_TRUE(std::isnan((*batch)[1]));
    EXPECT_NEAR((*batch)[2], 2.0, kTol);
    EXPECT_NEAR((*batch)[3], 3.0, kTol);
    EXPECT_NEAR((*batch)[4], 4.0, kTol);
    EXPECT_NEAR((*batch)[5], 5.0, kTol);
    EXPECT_NEAR((*batch)[6], 6.0, kTol);

    auto inc_res = agxx::indicators::Sma::create(3);
    ASSERT_TRUE(inc_res.has_value());
    auto& inc = *inc_res;
    EXPECT_EQ(inc.period(), 3u);
    EXPECT_FALSE(inc.ready());
    EXPECT_FALSE(inc.value().has_value());

    for (std::size_t i = 0; i < x.size(); ++i) {
        const auto res = inc.update(x[i]);
        if (i < 2) {
            EXPECT_FALSE(res.has_value());
            EXPECT_FALSE(inc.ready());
        } else {
            ASSERT_TRUE(res.has_value());
            EXPECT_TRUE(inc.ready());
            EXPECT_NEAR(*res, (*batch)[i], kTol);
            EXPECT_NEAR(*inc.value(), (*batch)[i], kTol);
        }
    }

    inc.reset();
    EXPECT_FALSE(inc.ready());
    EXPECT_FALSE(inc.value().has_value());
    EXPECT_FALSE(inc.update(10.0).has_value());
    EXPECT_FALSE(inc.update(20.0).has_value());
    const auto seeded = inc.update(30.0);
    ASSERT_TRUE(seeded.has_value());
    EXPECT_NEAR(*seeded, 20.0, kTol);
}

TEST(EmaTest, InvalidAndEdgeCases) {
    const auto bad_batch = agxx::indicators::ema({}, 0);
    ASSERT_FALSE(bad_batch.has_value());
    EXPECT_EQ(bad_batch.error().code, ErrorCode::invalid_period);

    const auto bad_inc = agxx::indicators::Ema::create(0);
    ASSERT_FALSE(bad_inc.has_value());
    EXPECT_EQ(bad_inc.error().code, ErrorCode::invalid_period);

    for (double bad_alpha : {0.0, -0.1, 1.01, kNaN, std::numeric_limits<double>::infinity()}) {
        const auto res = agxx::indicators::Ema::from_alpha(bad_alpha);
        ASSERT_FALSE(res.has_value());
        EXPECT_EQ(res.error().code, ErrorCode::invalid_argument);
    }

    const auto empty = agxx::indicators::ema({}, 3);
    ASSERT_TRUE(empty.has_value());
    EXPECT_TRUE(empty->empty());

    const std::vector<double> x{10.0, 20.0};
    const auto too_long = agxx::indicators::ema(x, 3);
    ASSERT_TRUE(too_long.has_value());
    ASSERT_EQ(too_long->size(), 2u);
    EXPECT_TRUE(std::isnan((*too_long)[0]));
    EXPECT_TRUE(std::isnan((*too_long)[1]));

    const auto p1 = agxx::indicators::ema(x, 1);
    ASSERT_TRUE(p1.has_value());
    ASSERT_EQ(p1->size(), 2u);
    EXPECT_NEAR((*p1)[0], 10.0, kTol);
    EXPECT_NEAR((*p1)[1], 20.0, kTol);
}

TEST(EmaTest, BatchMatchesIncrementalPeriodSeed) {
    const std::vector<double> x{2.0, 4.0, 6.0, 8.0, 10.0, 12.0};
    const std::size_t period = 3;
    const double alpha = 2.0 / (period + 1.0);
    const auto batch = agxx::indicators::ema(x, period);
    ASSERT_TRUE(batch.has_value());
    ASSERT_EQ(batch->size(), x.size());
    EXPECT_TRUE(std::isnan((*batch)[0]));
    EXPECT_TRUE(std::isnan((*batch)[1]));
    const double e2 = 4.0;
    const double e3 = alpha * 8.0 + (1.0 - alpha) * e2;
    const double e4 = alpha * 10.0 + (1.0 - alpha) * e3;
    const double e5 = alpha * 12.0 + (1.0 - alpha) * e4;
    EXPECT_NEAR((*batch)[2], e2, kTol);
    EXPECT_NEAR((*batch)[3], e3, kTol);
    EXPECT_NEAR((*batch)[4], e4, kTol);
    EXPECT_NEAR((*batch)[5], e5, kTol);

    auto inc_res = agxx::indicators::Ema::create(period);
    ASSERT_TRUE(inc_res.has_value());
    auto& inc = *inc_res;
    EXPECT_NEAR(inc.alpha(), alpha, kTol);
    EXPECT_FALSE(inc.ready());
    for (std::size_t i = 0; i < x.size(); ++i) {
        const auto res = inc.update(x[i]);
        if (i < period - 1) {
            EXPECT_FALSE(res.has_value());
        } else {
            ASSERT_TRUE(res.has_value());
            EXPECT_NEAR(*res, (*batch)[i], kTol);
        }
    }

    inc.reset();
    EXPECT_FALSE(inc.ready());
    EXPECT_FALSE(inc.value().has_value());
    EXPECT_FALSE(inc.update(2.0).has_value());
    EXPECT_FALSE(inc.update(4.0).has_value());
    EXPECT_NEAR(*inc.update(6.0), e2, kTol);
}

TEST(EmaTest, FromAlphaSeedsOnFirstValue) {
    auto ema_one_res = agxx::indicators::Ema::from_alpha(1.0);
    ASSERT_TRUE(ema_one_res.has_value());
    auto& ema_one = *ema_one_res;
    EXPECT_NEAR(ema_one.alpha(), 1.0, kTol);
    EXPECT_NEAR(*ema_one.update(5.0), 5.0, kTol);
    EXPECT_NEAR(*ema_one.update(-3.0), -3.0, kTol);

    auto inc_res = agxx::indicators::Ema::from_alpha(0.25);
    ASSERT_TRUE(inc_res.has_value());
    auto& inc = *inc_res;
    EXPECT_FALSE(inc.ready());
    const auto v0 = inc.update(10.0);
    ASSERT_TRUE(v0.has_value());
    EXPECT_NEAR(*v0, 10.0, kTol);
    EXPECT_NEAR(*inc.update(14.0), 11.0, kTol);
    EXPECT_NEAR(*inc.update(15.0), 12.0, kTol);

    inc.reset();
    EXPECT_FALSE(inc.ready());
    EXPECT_NEAR(*inc.update(20.0), 20.0, kTol);
}

TEST(VolatilityTest, InvalidAndEdgeCases) {
    const std::vector<double> x{1.0, 2.0, 3.0};
    EXPECT_EQ(agxx::indicators::rolling_volatility(x, 0).error().code, ErrorCode::invalid_window);
    EXPECT_EQ(agxx::indicators::rolling_volatility(x, 1, 1).error().code,
              ErrorCode::invalid_window);
    EXPECT_EQ(agxx::indicators::rolling_volatility(x, 2, 2).error().code,
              ErrorCode::invalid_window);
    EXPECT_EQ(agxx::indicators::RollingVolatility::create(0).error().code,
              ErrorCode::invalid_window);
    EXPECT_EQ(agxx::indicators::RollingVolatility::create(1, 1).error().code,
              ErrorCode::invalid_window);

    const auto empty = agxx::indicators::rolling_volatility({}, 3);
    ASSERT_TRUE(empty.has_value());
    EXPECT_TRUE(empty->empty());

    const auto too_long = agxx::indicators::rolling_volatility(x, 4);
    ASSERT_TRUE(too_long.has_value());
    ASSERT_EQ(too_long->size(), x.size());
    for (double v : *too_long) {
        EXPECT_TRUE(std::isnan(v));
    }

    const std::vector<double> constant{5.0, 5.0, 5.0, 5.0};
    const auto const_vol = agxx::indicators::rolling_volatility(constant, 3);
    ASSERT_TRUE(const_vol.has_value());
    ASSERT_EQ(const_vol->size(), constant.size());
    EXPECT_TRUE(std::isnan((*const_vol)[0]));
    EXPECT_TRUE(std::isnan((*const_vol)[1]));
    EXPECT_NEAR((*const_vol)[2], 0.0, kTol);
    EXPECT_NEAR((*const_vol)[3], 0.0, kTol);
}

TEST(VolatilityTest, BatchIncrementalResetAndStability) {
    const std::vector<double> x{1.0, 3.0, 5.0, 7.0, 1.0};
    const auto sample = agxx::indicators::rolling_volatility(x, 3, 1);
    ASSERT_TRUE(sample.has_value());
    ASSERT_EQ(sample->size(), x.size());
    EXPECT_TRUE(std::isnan((*sample)[0]));
    EXPECT_TRUE(std::isnan((*sample)[1]));
    EXPECT_NEAR((*sample)[2], 2.0, kTol);
    EXPECT_NEAR((*sample)[3], 2.0, kTol);
    EXPECT_NEAR((*sample)[4], std::sqrt((4.0 + 64.0 + 100.0) / 18.0), kTol);

    const auto pop = agxx::indicators::rolling_volatility(x, 3, 0);
    ASSERT_TRUE(pop.has_value());
    EXPECT_NEAR((*pop)[2], std::sqrt(8.0 / 3.0), kTol);

    auto inc_res = agxx::indicators::RollingVolatility::create(3, 1);
    ASSERT_TRUE(inc_res.has_value());
    auto& inc = *inc_res;
    EXPECT_EQ(inc.window(), 3u);
    EXPECT_EQ(inc.ddof(), 1u);
    EXPECT_FALSE(inc.ready());
    for (std::size_t i = 0; i < x.size(); ++i) {
        const auto res = inc.update(x[i]);
        if (i < 2) {
            EXPECT_FALSE(res.has_value());
        } else {
            ASSERT_TRUE(res.has_value());
            EXPECT_NEAR(*res, (*sample)[i], kTol);
        }
    }

    inc.reset();
    EXPECT_FALSE(inc.ready());
    EXPECT_FALSE(inc.value().has_value());

    const double base = 1e9;
    const std::vector<double> shifted{base + 1.0, base + 3.0, base + 5.0, base + 7.0};
    const auto shifted_vol = agxx::indicators::rolling_volatility(shifted, 3, 1);
    ASSERT_TRUE(shifted_vol.has_value());
    EXPECT_NEAR((*shifted_vol)[2], 2.0, 1e-6);
    EXPECT_NEAR((*shifted_vol)[3], 2.0, 1e-6);

    auto inc_shifted_res = agxx::indicators::RollingVolatility::create(3, 1);
    ASSERT_TRUE(inc_shifted_res.has_value());
    auto& inc_shifted = *inc_shifted_res;
    EXPECT_FALSE(inc_shifted.update(base + 1.0).has_value());
    EXPECT_FALSE(inc_shifted.update(base + 3.0).has_value());
    EXPECT_NEAR(*inc_shifted.update(base + 5.0), 2.0, 1e-6);
    EXPECT_NEAR(*inc_shifted.update(base + 7.0), 2.0, 1e-6);
}

TEST(RsiTest, InvalidAndEdgeCases) {
    const auto bad_batch = agxx::indicators::rsi({}, 0);
    ASSERT_FALSE(bad_batch.has_value());
    EXPECT_EQ(bad_batch.error().code, ErrorCode::invalid_period);

    const auto bad_inc = agxx::indicators::Rsi::create(0);
    ASSERT_FALSE(bad_inc.has_value());
    EXPECT_EQ(bad_inc.error().code, ErrorCode::invalid_period);

    const auto empty = agxx::indicators::rsi({}, 3);
    ASSERT_TRUE(empty.has_value());
    EXPECT_TRUE(empty->empty());

    const std::vector<double> short_prices{10.0, 11.0, 12.0};
    const auto too_short = agxx::indicators::rsi(short_prices, 3);
    ASSERT_TRUE(too_short.has_value());
    ASSERT_EQ(too_short->size(), 3u);
    for (double v : *too_short) {
        EXPECT_TRUE(std::isnan(v));
    }

    const std::vector<double> flat{50.0, 50.0, 50.0, 50.0, 50.0};
    const auto flat_rsi = agxx::indicators::rsi(flat, 3);
    ASSERT_TRUE(flat_rsi.has_value());
    EXPECT_TRUE(std::isnan((*flat_rsi)[2]));
    EXPECT_NEAR((*flat_rsi)[3], 50.0, kTol);
    EXPECT_NEAR((*flat_rsi)[4], 50.0, kTol);

    const std::vector<double> up{10.0, 11.0, 12.0, 13.0, 14.0};
    const auto up_rsi = agxx::indicators::rsi(up, 3);
    ASSERT_TRUE(up_rsi.has_value());
    EXPECT_TRUE(std::isnan((*up_rsi)[2]));
    EXPECT_NEAR((*up_rsi)[3], 100.0, kTol);
    EXPECT_NEAR((*up_rsi)[4], 100.0, kTol);

    const std::vector<double> down{14.0, 13.0, 12.0, 11.0, 10.0};
    const auto down_rsi = agxx::indicators::rsi(down, 3);
    ASSERT_TRUE(down_rsi.has_value());
    EXPECT_TRUE(std::isnan((*down_rsi)[2]));
    EXPECT_NEAR((*down_rsi)[3], 0.0, kTol);
    EXPECT_NEAR((*down_rsi)[4], 0.0, kTol);
}

TEST(RsiTest, WilderSmoothingMatchesIncrementalAndReset) {
    const std::vector<double> prices{10.0, 12.0, 11.0, 14.0, 13.0, 15.0};
    const std::size_t period = 3;
    const auto batch = agxx::indicators::rsi(prices, period);
    ASSERT_TRUE(batch.has_value());
    ASSERT_EQ(batch->size(), prices.size());
    EXPECT_TRUE(std::isnan((*batch)[0]));
    EXPECT_TRUE(std::isnan((*batch)[1]));
    EXPECT_TRUE(std::isnan((*batch)[2]));

    double avg_gain = (2.0 + 0.0 + 3.0) / 3.0;
    double avg_loss = (0.0 + 1.0 + 0.0) / 3.0;
    const double expected_3 = 100.0 - 100.0 / (1.0 + avg_gain / avg_loss);
    EXPECT_NEAR((*batch)[3], expected_3, kTol);

    avg_gain = (avg_gain * 2.0 + 0.0) / 3.0;
    avg_loss = (avg_loss * 2.0 + 1.0) / 3.0;
    const double expected_4 = 100.0 - 100.0 / (1.0 + avg_gain / avg_loss);
    EXPECT_NEAR((*batch)[4], expected_4, kTol);

    avg_gain = (avg_gain * 2.0 + 2.0) / 3.0;
    avg_loss = (avg_loss * 2.0 + 0.0) / 3.0;
    const double expected_5 = 100.0 - 100.0 / (1.0 + avg_gain / avg_loss);
    EXPECT_NEAR((*batch)[5], expected_5, kTol);

    auto inc_res = agxx::indicators::Rsi::create(period);
    ASSERT_TRUE(inc_res.has_value());
    auto& inc = *inc_res;
    EXPECT_EQ(inc.period(), period);
    EXPECT_FALSE(inc.ready());
    for (std::size_t i = 0; i < prices.size(); ++i) {
        const auto res = inc.update(prices[i]);
        if (i < period) {
            EXPECT_FALSE(res.has_value());
            EXPECT_FALSE(inc.ready());
        } else {
            ASSERT_TRUE(res.has_value());
            EXPECT_TRUE(inc.ready());
            EXPECT_NEAR(*res, (*batch)[i], kTol);
            EXPECT_NEAR(*inc.value(), (*batch)[i], kTol);
        }
    }

    inc.reset();
    EXPECT_FALSE(inc.ready());
    EXPECT_FALSE(inc.value().has_value());
    EXPECT_FALSE(inc.update(10.0).has_value());
    EXPECT_FALSE(inc.update(12.0).has_value());
    EXPECT_FALSE(inc.update(11.0).has_value());
    EXPECT_NEAR(*inc.update(14.0), expected_3, kTol);
}

} // namespace

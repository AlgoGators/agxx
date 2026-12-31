#include "agxx/finance/returns.hpp"
#include "agxx/finance/risk.hpp"

#include <array>
#include <cmath>
#include <gtest/gtest.h>
#include <limits>
#include <vector>

namespace {

using agxx::common::ErrorCode;
using agxx::finance::annualized_volatility;
using agxx::finance::cumulative_returns;
using agxx::finance::log_returns;
using agxx::finance::max_drawdown;
using agxx::finance::sharpe_ratio;
using agxx::finance::simple_returns;

constexpr double kNaN = std::numeric_limits<double>::quiet_NaN();
constexpr double kTol = 1e-12;

TEST(SimpleReturnsTest, EmptyAndSingleElement) {
    const std::vector<double> empty;
    const auto empty_res = simple_returns(empty);
    ASSERT_TRUE(empty_res.has_value());
    EXPECT_TRUE(empty_res->empty());

    const std::array<double, 1> single{100.0};
    const auto out = simple_returns(single);
    ASSERT_TRUE(out.has_value());
    ASSERT_EQ(out->size(), 1U);
    EXPECT_TRUE(std::isnan((*out)[0]));

    const std::array<double, 1> single_zero{0.0};
    const auto out_zero = simple_returns(single_zero);
    ASSERT_TRUE(out_zero.has_value());
    ASSERT_EQ(out_zero->size(), 1U);
    EXPECT_TRUE(std::isnan((*out_zero)[0]));
}

TEST(SimpleReturnsTest, ComputesAlignedPeriodReturns) {
    const std::array<double, 4> prices{100.0, 110.0, 99.0, 0.0};
    const auto out = simple_returns(prices);
    ASSERT_TRUE(out.has_value());
    ASSERT_EQ(out->size(), 4U);
    EXPECT_TRUE(std::isnan((*out)[0]));
    EXPECT_NEAR((*out)[1], 0.10, kTol);
    EXPECT_NEAR((*out)[2], -0.10, kTol);
    EXPECT_NEAR((*out)[3], -1.0, kTol);
}

TEST(SimpleReturnsTest, ZeroDenominatorReturnsDomainError) {
    const std::array<double, 3> prices{100.0, 0.0, 50.0};
    const auto res1 = simple_returns(prices);
    ASSERT_FALSE(res1.has_value());
    EXPECT_EQ(res1.error().code, ErrorCode::domain_error);

    const std::array<double, 2> starts_zero{0.0, 10.0};
    const auto res2 = simple_returns(starts_zero);
    ASSERT_FALSE(res2.has_value());
    EXPECT_EQ(res2.error().code, ErrorCode::domain_error);
}

TEST(SimpleReturnsTest, PropagatesNaN) {
    const std::array<double, 4> prices{100.0, kNaN, 120.0, 150.0};
    const auto out = simple_returns(prices);
    ASSERT_TRUE(out.has_value());
    ASSERT_EQ(out->size(), 4U);
    EXPECT_TRUE(std::isnan((*out)[0]));
    EXPECT_TRUE(std::isnan((*out)[1]));
    EXPECT_TRUE(std::isnan((*out)[2]));
    EXPECT_NEAR((*out)[3], 0.25, kTol);
}

TEST(LogReturnsTest, EmptyAndSingleElement) {
    const std::vector<double> empty;
    const auto empty_res = log_returns(empty);
    ASSERT_TRUE(empty_res.has_value());
    EXPECT_TRUE(empty_res->empty());

    const std::array<double, 1> single{100.0};
    const auto out = log_returns(single);
    ASSERT_TRUE(out.has_value());
    ASSERT_EQ(out->size(), 1U);
    EXPECT_TRUE(std::isnan((*out)[0]));
}

TEST(LogReturnsTest, NonPositivePricesReturnDomainError) {
    const auto r1 = log_returns(std::array<double, 1>{0.0});
    ASSERT_FALSE(r1.has_value());
    EXPECT_EQ(r1.error().code, ErrorCode::domain_error);

    const auto r2 = log_returns(std::array<double, 1>{-1.0});
    ASSERT_FALSE(r2.has_value());
    EXPECT_EQ(r2.error().code, ErrorCode::domain_error);

    const auto r3 = log_returns(std::array<double, 3>{10.0, 0.0, 12.0});
    ASSERT_FALSE(r3.has_value());
    EXPECT_EQ(r3.error().code, ErrorCode::domain_error);

    const auto r4 = log_returns(std::array<double, 3>{10.0, 12.0, -5.0});
    ASSERT_FALSE(r4.has_value());
    EXPECT_EQ(r4.error().code, ErrorCode::domain_error);
}

TEST(LogReturnsTest, ComputesAlignedLogReturnsAndIsAdditive) {
    const std::array<double, 4> prices{100.0, 125.0, 80.0, 200.0};
    const auto out = log_returns(prices);
    ASSERT_TRUE(out.has_value());
    ASSERT_EQ(out->size(), 4U);
    EXPECT_TRUE(std::isnan((*out)[0]));
    EXPECT_NEAR((*out)[1], std::log(1.25), kTol);
    EXPECT_NEAR((*out)[2], std::log(80.0 / 125.0), kTol);
    EXPECT_NEAR((*out)[3], std::log(2.5), kTol);
    EXPECT_NEAR((*out)[1] + (*out)[2] + (*out)[3], std::log(prices.back() / prices.front()), kTol);
}

TEST(LogReturnsTest, PropagatesNaN) {
    const std::array<double, 4> prices{100.0, kNaN, 120.0, 150.0};
    const auto out = log_returns(prices);
    ASSERT_TRUE(out.has_value());
    ASSERT_EQ(out->size(), 4U);
    EXPECT_TRUE(std::isnan((*out)[0]));
    EXPECT_TRUE(std::isnan((*out)[1]));
    EXPECT_TRUE(std::isnan((*out)[2]));
    EXPECT_NEAR((*out)[3], std::log(1.25), kTol);
}

TEST(CumulativeReturnsTest, EmptyAndAllNaN) {
    const std::vector<double> empty;
    EXPECT_TRUE(cumulative_returns(empty).empty());

    const std::array<double, 2> nans{kNaN, kNaN};
    const auto out = cumulative_returns(nans);
    ASSERT_EQ(out.size(), 2U);
    EXPECT_TRUE(std::isnan(out[0]));
    EXPECT_TRUE(std::isnan(out[1]));
}

TEST(CumulativeReturnsTest, ComposesWithSimpleReturns) {
    const std::array<double, 4> prices{100.0, 110.0, 99.0, 148.5};
    const auto rets = simple_returns(prices);
    ASSERT_TRUE(rets.has_value());
    const auto cum = cumulative_returns(*rets);
    ASSERT_EQ(cum.size(), 4U);
    EXPECT_TRUE(std::isnan(cum[0]));
    EXPECT_NEAR(cum[1], 0.10, kTol);
    EXPECT_NEAR(cum[2], -0.01, kTol);
    EXPECT_NEAR(cum[3], 0.485, kTol);
}

TEST(CumulativeReturnsTest, InteriorNaNEmitsNaNAndContinuesCompounding) {
    const std::array<double, 5> rets{kNaN, 0.10, kNaN, 0.20, -0.50};
    const auto cum = cumulative_returns(rets);
    ASSERT_EQ(cum.size(), 5U);
    EXPECT_TRUE(std::isnan(cum[0]));
    EXPECT_NEAR(cum[1], 0.10, kTol);
    EXPECT_TRUE(std::isnan(cum[2]));
    EXPECT_NEAR(cum[3], 1.10 * 1.20 - 1.0, kTol);
    EXPECT_NEAR(cum[4], 1.10 * 1.20 * 0.50 - 1.0, kTol);
}

TEST(CumulativeReturnsTest, TotalLossStaysAtMinusOne) {
    const std::array<double, 3> rets{0.10, -1.0, 0.50};
    const auto cum = cumulative_returns(rets);
    ASSERT_EQ(cum.size(), 3U);
    EXPECT_NEAR(cum[0], 0.10, kTol);
    EXPECT_NEAR(cum[1], -1.0, kTol);
    EXPECT_NEAR(cum[2], -1.0, kTol);
}

TEST(AnnualizedVolatilityTest, InvalidInputsReturnErrors) {
    const std::vector<double> empty;
    const auto r_empty = annualized_volatility(empty);
    ASSERT_FALSE(r_empty.has_value());
    EXPECT_EQ(r_empty.error().code, ErrorCode::empty_input);

    const auto r_one = annualized_volatility(std::array<double, 1>{0.01}, 252.0, 1);
    ASSERT_FALSE(r_one.has_value());
    EXPECT_EQ(r_one.error().code, ErrorCode::insufficient_data);

    const auto r_empty_ddof0 = annualized_volatility(empty, 252.0, 0);
    ASSERT_FALSE(r_empty_ddof0.has_value());
    EXPECT_EQ(r_empty_ddof0.error().code, ErrorCode::empty_input);

    const std::array<double, 3> rets{0.01, 0.02, 0.03};
    const auto r_zero_ppy = annualized_volatility(rets, 0.0);
    ASSERT_FALSE(r_zero_ppy.has_value());
    EXPECT_EQ(r_zero_ppy.error().code, ErrorCode::invalid_argument);

    const auto r_neg_ppy = annualized_volatility(rets, -252.0);
    ASSERT_FALSE(r_neg_ppy.has_value());
    EXPECT_EQ(r_neg_ppy.error().code, ErrorCode::invalid_argument);

    const auto r_nan_ppy = annualized_volatility(rets, kNaN);
    ASSERT_FALSE(r_nan_ppy.has_value());
    EXPECT_EQ(r_nan_ppy.error().code, ErrorCode::invalid_argument);
}

TEST(AnnualizedVolatilityTest, ConstantAndKnownSeries) {
    const std::array<double, 4> constant{0.02, 0.02, 0.02, 0.02};
    const auto const_vol = annualized_volatility(constant);
    ASSERT_TRUE(const_vol.has_value());
    EXPECT_DOUBLE_EQ(*const_vol, 0.0);

    const std::array<double, 4> rets{-0.01, 0.01, -0.01, 0.01};
    const double expected_sample = std::sqrt(0.0004 / 3.0) * std::sqrt(252.0);
    const auto sample_vol = annualized_volatility(rets, 252.0, 1);
    ASSERT_TRUE(sample_vol.has_value());
    EXPECT_NEAR(*sample_vol, expected_sample, kTol);

    const auto pop_vol = annualized_volatility(rets, 100.0, 0);
    ASSERT_TRUE(pop_vol.has_value());
    EXPECT_NEAR(*pop_vol, 0.10, kTol);
}

TEST(MaxDrawdownTest, InvalidInputsReturnErrors) {
    const std::vector<double> empty;
    const auto r_empty = max_drawdown(empty);
    ASSERT_FALSE(r_empty.has_value());
    EXPECT_EQ(r_empty.error().code, ErrorCode::empty_input);

    const auto r_zero = max_drawdown(std::array<double, 2>{1.0, 0.0});
    ASSERT_FALSE(r_zero.has_value());
    EXPECT_EQ(r_zero.error().code, ErrorCode::domain_error);

    const auto r_neg = max_drawdown(std::array<double, 2>{1.0, -0.5});
    ASSERT_FALSE(r_neg.has_value());
    EXPECT_EQ(r_neg.error().code, ErrorCode::domain_error);
}

TEST(MaxDrawdownTest, EdgeAndNormalCurves) {
    const auto single = max_drawdown(std::array<double, 1>{100.0});
    ASSERT_TRUE(single.has_value());
    EXPECT_DOUBLE_EQ(*single, 0.0);

    const auto rising = max_drawdown(std::array<double, 4>{1.0, 2.0, 3.0, 4.0});
    ASSERT_TRUE(rising.has_value());
    EXPECT_DOUBLE_EQ(*rising, 0.0);

    const auto flat = max_drawdown(std::array<double, 3>{2.0, 2.0, 2.0});
    ASSERT_TRUE(flat.has_value());
    EXPECT_DOUBLE_EQ(*flat, 0.0);

    const std::array<double, 6> curve{100.0, 120.0, 90.0, 150.0, 120.0, 160.0};
    const auto dd = max_drawdown(curve);
    ASSERT_TRUE(dd.has_value());
    EXPECT_NEAR(*dd, 0.25, kTol);

    const std::array<double, 4> late_max{100.0, 90.0, 200.0, 100.0};
    const auto late_dd = max_drawdown(late_max);
    ASSERT_TRUE(late_dd.has_value());
    EXPECT_NEAR(*late_dd, 0.50, kTol);
}

TEST(SharpeRatioTest, InvalidInputsReturnErrors) {
    const std::vector<double> empty;
    const std::array<double, 3> rets{0.01, 0.02, 0.03};

    const auto r_empty = sharpe_ratio(empty);
    ASSERT_FALSE(r_empty.has_value());
    EXPECT_EQ(r_empty.error().code, ErrorCode::empty_input);

    const auto r_one = sharpe_ratio(std::array<double, 1>{0.01}, 0.0, 252.0, 1);
    ASSERT_FALSE(r_one.has_value());
    EXPECT_EQ(r_one.error().code, ErrorCode::insufficient_data);

    const auto r_nan_rf = sharpe_ratio(rets, kNaN);
    ASSERT_FALSE(r_nan_rf.has_value());
    EXPECT_EQ(r_nan_rf.error().code, ErrorCode::invalid_argument);

    const auto r_zero_ppy = sharpe_ratio(rets, 0.0, 0.0);
    ASSERT_FALSE(r_zero_ppy.has_value());
    EXPECT_EQ(r_zero_ppy.error().code, ErrorCode::invalid_argument);

    const auto r_neg_ppy = sharpe_ratio(rets, 0.0, -12.0);
    ASSERT_FALSE(r_neg_ppy.has_value());
    EXPECT_EQ(r_neg_ppy.error().code, ErrorCode::invalid_argument);

    const auto r_nan_ppy = sharpe_ratio(rets, 0.0, kNaN);
    ASSERT_FALSE(r_nan_ppy.has_value());
    EXPECT_EQ(r_nan_ppy.error().code, ErrorCode::invalid_argument);
}

TEST(SharpeRatioTest, ConstantReturnsYieldNaN) {
    const std::array<double, 4> constant{0.01, 0.01, 0.01, 0.01};
    const auto s1 = sharpe_ratio(constant, 0.0);
    ASSERT_TRUE(s1.has_value());
    EXPECT_TRUE(std::isnan(*s1));

    const auto s2 = sharpe_ratio(constant, 0.01);
    ASSERT_TRUE(s2.has_value());
    EXPECT_TRUE(std::isnan(*s2));
}

TEST(SharpeRatioTest, ComputesAnnualizedSharpeWithRiskFreeAndDdof) {
    const std::array<double, 4> rets{0.00, 0.02, 0.00, 0.02};
    const auto pos = sharpe_ratio(rets, 0.005, 100.0, 0);
    ASSERT_TRUE(pos.has_value());
    EXPECT_NEAR(*pos, 5.0, kTol);

    const auto neg = sharpe_ratio(rets, 0.015, 100.0, 0);
    ASSERT_TRUE(neg.has_value());
    EXPECT_NEAR(*neg, -5.0, kTol);

    const double expected_sample = (0.01 / std::sqrt(0.0004 / 3.0)) * std::sqrt(252.0);
    const auto sample = sharpe_ratio(rets, 0.0, 252.0, 1);
    ASSERT_TRUE(sample.has_value());
    EXPECT_NEAR(*sample, expected_sample, kTol);
}

} // namespace

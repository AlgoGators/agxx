#include "agxx/strategies/strategies.hpp"

#include <array>
#include <gtest/gtest.h>
#include <limits>
#include <vector>

namespace {

using agxx::common::ErrorCode;
using agxx::signals::Signal;
using agxx::strategies::ma_crossover_signals;
using agxx::strategies::mean_reversion_signals;
using agxx::strategies::momentum_signals;

constexpr double kNaN = std::numeric_limits<double>::quiet_NaN();

TEST(MaCrossoverSignalsTest, InvalidPeriodsReturnError) {
    const std::array<double, 5> prices{1.0, 2.0, 3.0, 4.0, 5.0};
    const auto r1 = ma_crossover_signals(prices, 0, 3);
    ASSERT_FALSE(r1.has_value());
    EXPECT_EQ(r1.error().code, ErrorCode::invalid_period);

    const auto r2 = ma_crossover_signals(prices, 3, 3);
    ASSERT_FALSE(r2.has_value());
    EXPECT_EQ(r2.error().code, ErrorCode::invalid_period);

    const auto r3 = ma_crossover_signals(prices, 4, 3);
    ASSERT_FALSE(r3.has_value());
    EXPECT_EQ(r3.error().code, ErrorCode::invalid_period);
}

TEST(MaCrossoverSignalsTest, EmptyAndWarmUp) {
    const std::vector<double> empty;
    const auto empty_res = ma_crossover_signals(empty, 2, 4);
    ASSERT_TRUE(empty_res.has_value());
    EXPECT_TRUE(empty_res->empty());

    const std::array<double, 3> short_prices{1.0, 2.0, 3.0};
    const auto short_res = ma_crossover_signals(short_prices, 2, 4);
    ASSERT_TRUE(short_res.has_value());
    EXPECT_EQ(*short_res, (std::vector<Signal>{Signal::none, Signal::none, Signal::none}));
}

TEST(MaCrossoverSignalsTest, ConstantPricesEmitNone) {
    const std::array<double, 8> prices{50.0, 50.0, 50.0, 50.0, 50.0, 50.0, 50.0, 50.0};
    const auto res = ma_crossover_signals(prices, 2, 4);
    ASSERT_TRUE(res.has_value());
    ASSERT_EQ(res->size(), prices.size());
    for (Signal s : *res) {
        EXPECT_EQ(s, Signal::none);
    }
}

TEST(MaCrossoverSignalsTest, DetectsGoldenAndDeathCrossWithAlignment) {
    const std::array<double, 9> prices{10.0, 10.0, 10.0, 10.0, 20.0, 20.0, 5.0, 5.0, 5.0};
    const auto res = ma_crossover_signals(prices, 2, 4);
    ASSERT_TRUE(res.has_value());
    const std::vector<Signal> expected{
        Signal::none, Signal::none, Signal::none, Signal::none, Signal::buy,
        Signal::none, Signal::sell, Signal::none, Signal::none,
    };
    EXPECT_EQ(*res, expected);
}

TEST(MomentumSignalsTest, InvalidArgumentsReturnErrors) {
    const std::array<double, 4> prices{10.0, 11.0, 12.0, 13.0};
    const auto r1 = momentum_signals(prices, 0);
    ASSERT_FALSE(r1.has_value());
    EXPECT_EQ(r1.error().code, ErrorCode::invalid_period);

    const auto r2 = momentum_signals(prices, 1, -0.01);
    ASSERT_FALSE(r2.has_value());
    EXPECT_EQ(r2.error().code, ErrorCode::invalid_argument);

    const auto r3 = momentum_signals(prices, 1, kNaN);
    ASSERT_FALSE(r3.has_value());
    EXPECT_EQ(r3.error().code, ErrorCode::invalid_argument);
}

TEST(MomentumSignalsTest, ZeroBasePriceReturnsDomainError) {
    const std::array<double, 4> prices{10.0, 0.0, 12.0, 13.0};
    const auto r1 = momentum_signals(prices, 2);
    ASSERT_FALSE(r1.has_value());
    EXPECT_EQ(r1.error().code, ErrorCode::domain_error);

    const std::array<double, 4> trailing_zero{10.0, 11.0, 12.0, 0.0};
    const auto r2 = momentum_signals(trailing_zero, 2);
    ASSERT_TRUE(r2.has_value());
}

TEST(MomentumSignalsTest, EmptyAndShortInput) {
    const std::vector<double> empty;
    const auto empty_res = momentum_signals(empty, 2);
    ASSERT_TRUE(empty_res.has_value());
    EXPECT_TRUE(empty_res->empty());

    const std::array<double, 2> short_prices{10.0, 12.0};
    const auto short_res = momentum_signals(short_prices, 2);
    ASSERT_TRUE(short_res.has_value());
    EXPECT_EQ(*short_res, (std::vector<Signal>{Signal::none, Signal::none}));
}

TEST(MomentumSignalsTest, EmitsSignalsWithThresholdAndHandlesNaN) {
    const std::array<double, 6> prices{100.0, 100.0, 110.0, 111.0, 90.0, kNaN};
    const auto res = momentum_signals(prices, 2, 0.10);
    ASSERT_TRUE(res.has_value());
    const std::vector<Signal> expected{
        Signal::none, Signal::none, Signal::none, Signal::buy, Signal::sell, Signal::none,
    };
    EXPECT_EQ(*res, expected);
}

TEST(MeanReversionSignalsTest, InvalidArgumentsReturnErrors) {
    const std::array<double, 5> prices{10.0, 11.0, 12.0, 13.0, 14.0};
    const auto r1 = mean_reversion_signals(prices, 0);
    ASSERT_FALSE(r1.has_value());
    EXPECT_EQ(r1.error().code, ErrorCode::invalid_window);

    const auto r2 = mean_reversion_signals(prices, 1);
    ASSERT_FALSE(r2.has_value());
    EXPECT_EQ(r2.error().code, ErrorCode::invalid_window);

    const auto r3 = mean_reversion_signals(prices, 3, 0.0);
    ASSERT_FALSE(r3.has_value());
    EXPECT_EQ(r3.error().code, ErrorCode::invalid_argument);

    const auto r4 = mean_reversion_signals(prices, 3, -1.5);
    ASSERT_FALSE(r4.has_value());
    EXPECT_EQ(r4.error().code, ErrorCode::invalid_argument);

    const auto r5 = mean_reversion_signals(prices, 3, kNaN);
    ASSERT_FALSE(r5.has_value());
    EXPECT_EQ(r5.error().code, ErrorCode::invalid_argument);
}

TEST(MeanReversionSignalsTest, EmptyShortAndConstantEmitNone) {
    const std::vector<double> empty;
    const auto empty_res = mean_reversion_signals(empty, 3);
    ASSERT_TRUE(empty_res.has_value());
    EXPECT_TRUE(empty_res->empty());

    const std::array<double, 2> short_prices{1.0, 2.0};
    const auto short_res = mean_reversion_signals(short_prices, 3);
    ASSERT_TRUE(short_res.has_value());
    EXPECT_EQ(*short_res, (std::vector<Signal>{Signal::none, Signal::none}));

    const std::array<double, 8> constant{50.0, 50.0, 50.0, 50.0, 50.0, 50.0, 50.0, 50.0};
    const auto res = mean_reversion_signals(constant, 4, 1.0);
    ASSERT_TRUE(res.has_value());
    ASSERT_EQ(res->size(), constant.size());
    for (Signal s : *res) {
        EXPECT_EQ(s, Signal::none);
    }
}

TEST(MeanReversionSignalsTest, DetectsOversoldBuyAndOverboughtSell) {
    const std::array<double, 7> spike_up{100.0, 100.0, 100.0, 100.0, 100.0, 100.0, 200.0};
    const auto sell_res = mean_reversion_signals(spike_up, 7, 2.0);
    ASSERT_TRUE(sell_res.has_value());
    const std::vector<Signal> expected_sell{
        Signal::none, Signal::none, Signal::none, Signal::none,
        Signal::none, Signal::none, Signal::sell,
    };
    EXPECT_EQ(*sell_res, expected_sell);

    const std::array<double, 7> spike_down{100.0, 100.0, 100.0, 100.0, 100.0, 100.0, 0.0};
    const auto buy_res = mean_reversion_signals(spike_down, 7, 2.0);
    ASSERT_TRUE(buy_res.has_value());
    const std::vector<Signal> expected_buy{
        Signal::none, Signal::none, Signal::none, Signal::none,
        Signal::none, Signal::none, Signal::buy,
    };
    EXPECT_EQ(*buy_res, expected_buy);
}

TEST(MeanReversionSignalsTest, MildMoveWithinEntryZEmitsNone) {
    const std::array<double, 5> prices{100.0, 100.0, 200.0, 100.0, 100.0};
    const auto res = mean_reversion_signals(prices, 3, 2.0);
    ASSERT_TRUE(res.has_value());
    ASSERT_EQ(res->size(), prices.size());
    for (Signal s : *res) {
        EXPECT_EQ(s, Signal::none);
    }
}

} // namespace

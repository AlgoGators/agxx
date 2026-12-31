#include "agxx/signals/signals.hpp"

#include <array>
#include <cstdint>
#include <gtest/gtest.h>
#include <limits>
#include <vector>

namespace {

using agxx::common::ErrorCode;
using agxx::signals::crossover;
using agxx::signals::sign_signal;
using agxx::signals::Signal;
using agxx::signals::threshold_crossing;

constexpr double kNaN = std::numeric_limits<double>::quiet_NaN();

TEST(SignalEnumTest, UnderlyingValues) {
    EXPECT_EQ(static_cast<std::int8_t>(Signal::sell), -1);
    EXPECT_EQ(static_cast<std::int8_t>(Signal::none), 0);
    EXPECT_EQ(static_cast<std::int8_t>(Signal::buy), 1);
}

TEST(ThresholdCrossingTest, EmptyAndSingleElement) {
    const std::vector<double> empty;
    EXPECT_TRUE(threshold_crossing(empty, 0.0).empty());

    const std::array<double, 1> single{5.0};
    const auto out = threshold_crossing(single, 5.0);
    ASSERT_EQ(out.size(), 1U);
    EXPECT_EQ(out[0], Signal::none);
}

TEST(ThresholdCrossingTest, UpDownAndTouchTransitions) {
    const std::array<double, 9> series{0.0, 1.0, 2.0, 1.0, 0.5, 1.0, 1.5, 1.0, 0.5};
    const auto out = threshold_crossing(series, 1.0);
    const std::vector<Signal> expected{
        Signal::none, Signal::none, Signal::buy,  Signal::none, Signal::sell,
        Signal::none, Signal::buy,  Signal::none, Signal::sell,
    };
    EXPECT_EQ(out, expected);
}

TEST(ThresholdCrossingTest, TouchAndBounceUsesInclusiveBoundary) {
    const std::array<double, 6> series{0.0, 1.0, 0.0, 2.0, 1.0, 2.0};
    const auto out = threshold_crossing(series, 1.0);
    const std::vector<Signal> expected{
        Signal::none, Signal::none, Signal::sell, Signal::buy, Signal::none, Signal::buy,
    };
    EXPECT_EQ(out, expected);
}

TEST(ThresholdCrossingTest, HandlesNaNSeriesAndThreshold) {
    const std::array<double, 6> series{0.0, kNaN, 2.0, 0.0, kNaN, 0.0};
    const auto out = threshold_crossing(series, 1.0);
    const std::vector<Signal> expected{
        Signal::none, Signal::none, Signal::none, Signal::sell, Signal::none, Signal::none,
    };
    EXPECT_EQ(out, expected);

    const std::array<double, 3> valid{0.0, 2.0, 0.0};
    const auto nan_thresh = threshold_crossing(valid, kNaN);
    EXPECT_EQ(nan_thresh, (std::vector<Signal>{Signal::none, Signal::none, Signal::none}));
}

TEST(CrossoverTest, MismatchedSizesReturnError) {
    const std::array<double, 2> fast{1.0, 2.0};
    const std::array<double, 3> slow{1.0, 2.0, 3.0};
    const auto res = crossover(fast, slow);
    ASSERT_FALSE(res.has_value());
    EXPECT_EQ(res.error().code, ErrorCode::size_mismatch);
}

TEST(CrossoverTest, EmptyAndSingleElement) {
    const std::vector<double> empty;
    const auto empty_res = crossover(empty, empty);
    ASSERT_TRUE(empty_res.has_value());
    EXPECT_TRUE(empty_res->empty());

    const std::array<double, 1> a{1.0};
    const std::array<double, 1> b{0.0};
    const auto single_res = crossover(a, b);
    ASSERT_TRUE(single_res.has_value());
    EXPECT_EQ(*single_res, (std::vector<Signal>{Signal::none}));
}

TEST(CrossoverTest, GoldenDeathAndTouchCrosses) {
    const std::array<double, 8> fast{1.0, 2.0, 3.0, 2.0, 1.0, 2.0, 3.0, 2.0};
    const std::array<double, 8> slow{2.0, 2.0, 2.0, 2.0, 2.0, 2.0, 2.0, 2.0};
    const auto res = crossover(fast, slow);
    ASSERT_TRUE(res.has_value());
    const std::vector<Signal> expected{
        Signal::none, Signal::none, Signal::buy, Signal::none,
        Signal::sell, Signal::none, Signal::buy, Signal::none,
    };
    EXPECT_EQ(*res, expected);
}

TEST(CrossoverTest, TouchAndBounceUsesInclusiveBoundary) {
    const std::array<double, 5> fast{1.0, 2.0, 1.0, 2.0, 2.0};
    const std::array<double, 5> slow{2.0, 2.0, 2.0, 2.0, 2.0};
    const auto res = crossover(fast, slow);
    ASSERT_TRUE(res.has_value());
    EXPECT_EQ(*res, (std::vector<Signal>{Signal::none, Signal::none, Signal::sell, Signal::none,
                                         Signal::none}));
}

TEST(CrossoverTest, DirectCrossWithoutEquality) {
    const std::array<double, 3> fast{1.0, 5.0, 0.0};
    const std::array<double, 3> slow{3.0, 3.0, 3.0};
    const auto res = crossover(fast, slow);
    ASSERT_TRUE(res.has_value());
    EXPECT_EQ(*res, (std::vector<Signal>{Signal::none, Signal::buy, Signal::sell}));
}

TEST(CrossoverTest, NaNInAnyOfFourValuesEmitsNone) {
    const std::array<double, 6> fast{1.0, 3.0, kNaN, 1.0, 3.0, 1.0};
    const std::array<double, 6> slow{2.0, 2.0, 2.0, 2.0, kNaN, 2.0};
    const auto res = crossover(fast, slow);
    ASSERT_TRUE(res.has_value());
    const std::vector<Signal> expected{
        Signal::none, Signal::buy, Signal::none, Signal::none, Signal::none, Signal::none,
    };
    EXPECT_EQ(*res, expected);
}

TEST(SignSignalTest, InvalidDeadzoneReturnsError) {
    const std::array<double, 2> series{-1.0, 1.0};
    const auto neg = sign_signal(series, -0.1);
    ASSERT_FALSE(neg.has_value());
    EXPECT_EQ(neg.error().code, ErrorCode::invalid_argument);

    const auto nan = sign_signal(series, kNaN);
    ASSERT_FALSE(nan.has_value());
    EXPECT_EQ(nan.error().code, ErrorCode::invalid_argument);
}

TEST(SignSignalTest, EmptyAndDefaultDeadzone) {
    const std::vector<double> empty;
    const auto empty_res = sign_signal(empty);
    ASSERT_TRUE(empty_res.has_value());
    EXPECT_TRUE(empty_res->empty());

    const std::array<double, 5> series{-2.0, -0.0, 0.0, 0.5, kNaN};
    const auto res = sign_signal(series);
    ASSERT_TRUE(res.has_value());
    const std::vector<Signal> expected{
        Signal::sell, Signal::none, Signal::none, Signal::buy, Signal::none,
    };
    EXPECT_EQ(*res, expected);
}

TEST(SignSignalTest, DeadzoneBoundariesAreStrict) {
    const std::array<double, 7> series{-1.01, -1.0, -0.5, 0.0, 1.0, 1.01, kNaN};
    const auto res = sign_signal(series, 1.0);
    ASSERT_TRUE(res.has_value());
    const std::vector<Signal> expected{
        Signal::sell, Signal::none, Signal::none, Signal::none,
        Signal::none, Signal::buy,  Signal::none,
    };
    EXPECT_EQ(*res, expected);
}

} // namespace

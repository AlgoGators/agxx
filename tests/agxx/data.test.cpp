#include "agxx/data/rolling.hpp"
#include "agxx/data/transforms.hpp"

#include <cmath>
#include <gtest/gtest.h>
#include <limits>
#include <vector>

namespace {

using agxx::common::ErrorCode;

constexpr double kTol = 1e-12;
constexpr double kNaN = std::numeric_limits<double>::quiet_NaN();

TEST(TransformsTest, FirstDiffEmptyAndSingle) {
    EXPECT_TRUE(agxx::data::first_diff({}).empty());

    const std::vector<double> single{42.0};
    const auto out = agxx::data::first_diff(single);
    ASSERT_EQ(out.size(), 1u);
    EXPECT_TRUE(std::isnan(out[0]));
}

TEST(TransformsTest, FirstDiffValuesAndNaNPropagation) {
    const std::vector<double> x{10.0, 12.5, 9.0, 9.0, -1.0};
    const auto out = agxx::data::first_diff(x);
    ASSERT_EQ(out.size(), x.size());
    EXPECT_TRUE(std::isnan(out[0]));
    EXPECT_NEAR(out[1], 2.5, kTol);
    EXPECT_NEAR(out[2], -3.5, kTol);
    EXPECT_NEAR(out[3], 0.0, kTol);
    EXPECT_NEAR(out[4], -10.0, kTol);

    const std::vector<double> with_nan{1.0, kNaN, 3.0};
    const auto nan_out = agxx::data::first_diff(with_nan);
    ASSERT_EQ(nan_out.size(), 3u);
    EXPECT_TRUE(std::isnan(nan_out[0]));
    EXPECT_TRUE(std::isnan(nan_out[1]));
    EXPECT_TRUE(std::isnan(nan_out[2]));
}

TEST(TransformsTest, PctChangeEmptySingleAndNormal) {
    const auto empty_out = agxx::data::pct_change({});
    ASSERT_TRUE(empty_out.has_value());
    EXPECT_TRUE(empty_out->empty());

    const std::vector<double> single_zero{0.0};
    const auto single_out = agxx::data::pct_change(single_zero);
    ASSERT_TRUE(single_out.has_value());
    ASSERT_EQ(single_out->size(), 1u);
    EXPECT_TRUE(std::isnan((*single_out)[0]));

    const std::vector<double> x{100.0, 110.0, 99.0, -99.0};
    const auto out = agxx::data::pct_change(x);
    ASSERT_TRUE(out.has_value());
    ASSERT_EQ(out->size(), x.size());
    EXPECT_TRUE(std::isnan((*out)[0]));
    EXPECT_NEAR((*out)[1], 0.10, kTol);
    EXPECT_NEAR((*out)[2], -0.10, kTol);
    EXPECT_NEAR((*out)[3], -2.0, kTol);
}

TEST(TransformsTest, PctChangeErrorOnZeroDenominator) {
    const std::vector<double> x{1.0, 0.0, 2.0};
    const auto res = agxx::data::pct_change(x);
    ASSERT_FALSE(res.has_value());
    EXPECT_EQ(res.error().code, ErrorCode::domain_error);

    const std::vector<double> starts_zero{0.0, 1.0};
    const auto res2 = agxx::data::pct_change(starts_zero);
    ASSERT_FALSE(res2.has_value());
    EXPECT_EQ(res2.error().code, ErrorCode::domain_error);
}

TEST(TransformsTest, MinMaxNormalize) {
    const auto empty_res = agxx::data::min_max_normalize({});
    ASSERT_FALSE(empty_res.has_value());
    EXPECT_EQ(empty_res.error().code, ErrorCode::empty_input);

    const std::vector<double> single{7.0};
    const auto single_out = agxx::data::min_max_normalize(single);
    ASSERT_TRUE(single_out.has_value());
    ASSERT_EQ(single_out->size(), 1u);
    EXPECT_TRUE(std::isnan((*single_out)[0]));

    const std::vector<double> constant{5.0, 5.0, 5.0};
    const auto const_out = agxx::data::min_max_normalize(constant);
    ASSERT_TRUE(const_out.has_value());
    ASSERT_EQ(const_out->size(), constant.size());
    for (double v : *const_out) {
        EXPECT_TRUE(std::isnan(v));
    }

    const std::vector<double> x{-10.0, 0.0, 10.0, 30.0};
    const auto out = agxx::data::min_max_normalize(x);
    ASSERT_TRUE(out.has_value());
    ASSERT_EQ(out->size(), x.size());
    EXPECT_NEAR((*out)[0], 0.0, kTol);
    EXPECT_NEAR((*out)[1], 0.25, kTol);
    EXPECT_NEAR((*out)[2], 0.5, kTol);
    EXPECT_NEAR((*out)[3], 1.0, kTol);
}

TEST(TransformsTest, ZScoreInvalidAndConstant) {
    const auto e1 = agxx::data::z_score({});
    ASSERT_FALSE(e1.has_value());
    EXPECT_EQ(e1.error().code, ErrorCode::empty_input);

    const auto e2 = agxx::data::z_score({}, 0);
    ASSERT_FALSE(e2.has_value());
    EXPECT_EQ(e2.error().code, ErrorCode::empty_input);

    const std::vector<double> one{1.0};
    const auto e3 = agxx::data::z_score(one, 1);
    ASSERT_FALSE(e3.has_value());
    EXPECT_EQ(e3.error().code, ErrorCode::insufficient_data);

    const std::vector<double> two{1.0, 2.0};
    const auto e4 = agxx::data::z_score(two, 2);
    ASSERT_FALSE(e4.has_value());
    EXPECT_EQ(e4.error().code, ErrorCode::insufficient_data);

    const std::vector<double> constant{3.0, 3.0, 3.0};
    const auto const_out = agxx::data::z_score(constant, 1);
    ASSERT_TRUE(const_out.has_value());
    ASSERT_EQ(const_out->size(), constant.size());
    for (double v : *const_out) {
        EXPECT_TRUE(std::isnan(v));
    }
}

TEST(TransformsTest, ZScoreSamplePopulationAndStability) {
    const std::vector<double> x{2.0, 4.0, 4.0, 4.0, 5.0, 5.0, 7.0, 9.0};
    const auto z_pop = agxx::data::z_score(x, 0);
    ASSERT_TRUE(z_pop.has_value());
    ASSERT_EQ(z_pop->size(), x.size());
    EXPECT_NEAR((*z_pop)[0], -1.5, kTol);
    EXPECT_NEAR((*z_pop)[1], -0.5, kTol);
    EXPECT_NEAR((*z_pop)[7], 2.0, kTol);

    const auto z_sample = agxx::data::z_score(x, 1);
    ASSERT_TRUE(z_sample.has_value());
    const double scale = std::sqrt(7.0 / 8.0);
    for (std::size_t i = 0; i < x.size(); ++i) {
        EXPECT_NEAR((*z_sample)[i], (*z_pop)[i] * scale, kTol);
    }

    const double base = 1e9;
    const std::vector<double> shifted{base + 1.0, base + 2.0, base + 3.0, base + 4.0};
    const auto z_shifted = agxx::data::z_score(shifted, 1);
    const std::vector<double> unshifted{1.0, 2.0, 3.0, 4.0};
    const auto z_unshifted = agxx::data::z_score(unshifted, 1);
    ASSERT_TRUE(z_shifted.has_value());
    ASSERT_TRUE(z_unshifted.has_value());
    for (std::size_t i = 0; i < shifted.size(); ++i) {
        EXPECT_NEAR((*z_shifted)[i], (*z_unshifted)[i], 1e-6);
    }
}

TEST(RollingTest, RollingWindowsValidationAndZeroCopy) {
    const std::vector<double> x{1.0, 2.0, 3.0, 4.0, 5.0};
    const auto bad = agxx::data::rolling_windows(x, 0);
    ASSERT_FALSE(bad.has_value());
    EXPECT_EQ(bad.error().code, ErrorCode::invalid_window);

    const auto empty = agxx::data::rolling_windows({}, 3);
    ASSERT_TRUE(empty.has_value());
    EXPECT_TRUE(empty->empty());

    const auto too_long = agxx::data::rolling_windows(x, 6);
    ASSERT_TRUE(too_long.has_value());
    EXPECT_TRUE(too_long->empty());

    const auto full = agxx::data::rolling_windows(x, 5);
    ASSERT_TRUE(full.has_value());
    ASSERT_EQ(full->size(), 1u);
    EXPECT_EQ((*full)[0].data(), x.data());
    EXPECT_EQ((*full)[0].size(), 5u);

    const auto wins = agxx::data::rolling_windows(x, 3);
    ASSERT_TRUE(wins.has_value());
    ASSERT_EQ(wins->size(), 3u);
    for (std::size_t i = 0; i < wins->size(); ++i) {
        EXPECT_EQ((*wins)[i].data(), x.data() + i);
        EXPECT_EQ((*wins)[i].size(), 3u);
    }
    EXPECT_DOUBLE_EQ((*wins)[2][0], 3.0);
    EXPECT_DOUBLE_EQ((*wins)[2][2], 5.0);
}

TEST(RollingTest, RollingMeanValidationAlignmentAndValues) {
    const std::vector<double> x{1.0, 2.0, 3.0, 4.0, 5.0};
    const auto bad = agxx::data::rolling_mean(x, 0);
    ASSERT_FALSE(bad.has_value());
    EXPECT_EQ(bad.error().code, ErrorCode::invalid_window);

    const auto empty = agxx::data::rolling_mean({}, 3);
    ASSERT_TRUE(empty.has_value());
    EXPECT_TRUE(empty->empty());

    const auto too_long = agxx::data::rolling_mean(x, 10);
    ASSERT_TRUE(too_long.has_value());
    ASSERT_EQ(too_long->size(), x.size());
    for (double v : *too_long) {
        EXPECT_TRUE(std::isnan(v));
    }

    const auto w1 = agxx::data::rolling_mean(x, 1);
    ASSERT_TRUE(w1.has_value());
    ASSERT_EQ(w1->size(), x.size());
    for (std::size_t i = 0; i < x.size(); ++i) {
        EXPECT_DOUBLE_EQ((*w1)[i], x[i]);
    }

    const auto w3 = agxx::data::rolling_mean(x, 3);
    ASSERT_TRUE(w3.has_value());
    ASSERT_EQ(w3->size(), x.size());
    EXPECT_TRUE(std::isnan((*w3)[0]));
    EXPECT_TRUE(std::isnan((*w3)[1]));
    EXPECT_NEAR((*w3)[2], 2.0, kTol);
    EXPECT_NEAR((*w3)[3], 3.0, kTol);
    EXPECT_NEAR((*w3)[4], 4.0, kTol);
}

TEST(RollingTest, RollingZScoreValidationAlignmentAndEdgeCases) {
    const std::vector<double> x{10.0, 10.0, 10.0, 12.0, 14.0};
    const auto b1 = agxx::data::rolling_z_score(x, 0);
    ASSERT_FALSE(b1.has_value());
    EXPECT_EQ(b1.error().code, ErrorCode::invalid_window);

    const auto b2 = agxx::data::rolling_z_score(x, 1, 1);
    ASSERT_FALSE(b2.has_value());
    EXPECT_EQ(b2.error().code, ErrorCode::invalid_window);

    const auto b3 = agxx::data::rolling_z_score(x, 2, 2);
    ASSERT_FALSE(b3.has_value());
    EXPECT_EQ(b3.error().code, ErrorCode::invalid_window);

    const auto empty = agxx::data::rolling_z_score({}, 3);
    ASSERT_TRUE(empty.has_value());
    EXPECT_TRUE(empty->empty());

    const auto too_long = agxx::data::rolling_z_score(x, 10);
    ASSERT_TRUE(too_long.has_value());
    ASSERT_EQ(too_long->size(), x.size());
    for (double v : *too_long) {
        EXPECT_TRUE(std::isnan(v));
    }

    const auto z3 = agxx::data::rolling_z_score(x, 3, 1);
    ASSERT_TRUE(z3.has_value());
    ASSERT_EQ(z3->size(), x.size());
    EXPECT_TRUE(std::isnan((*z3)[0]));
    EXPECT_TRUE(std::isnan((*z3)[1]));
    EXPECT_TRUE(std::isnan((*z3)[2]));
    EXPECT_NEAR((*z3)[3], 2.0 / std::sqrt(3.0), kTol);
    EXPECT_NEAR((*z3)[4], 1.0, kTol);

    const auto z_pop = agxx::data::rolling_z_score(x, 3, 0);
    ASSERT_TRUE(z_pop.has_value());
    ASSERT_EQ(z_pop->size(), x.size());
    EXPECT_TRUE(std::isnan((*z_pop)[2]));
    const double mean4 = 12.0;
    const double sd4 = std::sqrt((4.0 + 0.0 + 4.0) / 3.0);
    EXPECT_NEAR((*z_pop)[4], (14.0 - mean4) / sd4, kTol);
}

TEST(RollingTest, RollingZScoreNumericalStability) {
    const double base = 1e9;
    const std::vector<double> shifted{base + 1.0, base + 2.0, base + 3.0, base + 5.0};
    const std::vector<double> unshifted{1.0, 2.0, 3.0, 5.0};
    const auto z_shifted = agxx::data::rolling_z_score(shifted, 3, 1);
    const auto z_unshifted = agxx::data::rolling_z_score(unshifted, 3, 1);
    ASSERT_TRUE(z_shifted.has_value());
    ASSERT_TRUE(z_unshifted.has_value());
    ASSERT_EQ(z_shifted->size(), z_unshifted->size());
    EXPECT_TRUE(std::isnan((*z_shifted)[0]));
    EXPECT_TRUE(std::isnan((*z_shifted)[1]));
    EXPECT_NEAR((*z_shifted)[2], (*z_unshifted)[2], 1e-6);
    EXPECT_NEAR((*z_shifted)[3], (*z_unshifted)[3], 1e-6);
}

} // namespace

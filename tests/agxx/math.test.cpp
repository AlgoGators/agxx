#include "agxx/common/constants.hpp"
#include "agxx/common/error.hpp"
#include "agxx/math/stats.hpp"
#include "agxx/math/vector_ops.hpp"

#include <cmath>
#include <gtest/gtest.h>
#include <limits>
#include <vector>

namespace {

using agxx::common::approx_equal;
using agxx::common::ErrorCode;
using agxx::common::nan;

TEST(MathStatsTest, MeanNormalAndEdgeCases) {
    const auto single = agxx::math::mean(std::vector<double>{42.0});
    ASSERT_TRUE(single.has_value());
    EXPECT_DOUBLE_EQ(*single, 42.0);

    const auto seq = agxx::math::mean(std::vector<double>{1.0, 2.0, 3.0, 4.0, 5.0});
    ASSERT_TRUE(seq.has_value());
    EXPECT_DOUBLE_EQ(*seq, 3.0);

    const auto symmetric = agxx::math::mean(std::vector<double>{-2.0, 0.0, 2.0});
    ASSERT_TRUE(symmetric.has_value());
    EXPECT_DOUBLE_EQ(*symmetric, 0.0);

    const auto with_nan = agxx::math::mean(std::vector<double>{1.0, nan, 3.0});
    ASSERT_TRUE(with_nan.has_value());
    EXPECT_TRUE(std::isnan(*with_nan));

    const auto empty = agxx::math::mean(std::vector<double>{});
    ASSERT_FALSE(empty.has_value());
    EXPECT_EQ(empty.error().code, ErrorCode::empty_input);
}

TEST(MathStatsTest, VarianceAndStddev) {
    const std::vector<double> data{2.0, 4.0, 4.0, 4.0, 5.0, 5.0, 7.0, 9.0};

    const auto var_pop = agxx::math::variance(data, 0);
    ASSERT_TRUE(var_pop.has_value());
    EXPECT_NEAR(*var_pop, 4.0, 1e-12);

    const auto sd_pop = agxx::math::stddev(data, 0);
    ASSERT_TRUE(sd_pop.has_value());
    EXPECT_NEAR(*sd_pop, 2.0, 1e-12);

    const auto var_sample = agxx::math::variance(data, 1);
    ASSERT_TRUE(var_sample.has_value());
    EXPECT_NEAR(*var_sample, 32.0 / 7.0, 1e-12);

    const auto sd_sample = agxx::math::stddev(data, 1);
    ASSERT_TRUE(sd_sample.has_value());
    EXPECT_NEAR(*sd_sample, std::sqrt(32.0 / 7.0), 1e-12);

    const std::vector<double> single{5.0};
    const auto single_var = agxx::math::variance(single, 0);
    ASSERT_TRUE(single_var.has_value());
    EXPECT_DOUBLE_EQ(*single_var, 0.0);

    const auto single_sd = agxx::math::stddev(single, 0);
    ASSERT_TRUE(single_sd.has_value());
    EXPECT_DOUBLE_EQ(*single_sd, 0.0);

    const auto single_ddof1_var = agxx::math::variance(single, 1);
    ASSERT_FALSE(single_ddof1_var.has_value());
    EXPECT_EQ(single_ddof1_var.error().code, ErrorCode::insufficient_data);

    const auto single_ddof1_sd = agxx::math::stddev(single, 1);
    ASSERT_FALSE(single_ddof1_sd.has_value());
    EXPECT_EQ(single_ddof1_sd.error().code, ErrorCode::insufficient_data);

    const auto empty_var = agxx::math::variance(std::vector<double>{}, 0);
    ASSERT_FALSE(empty_var.has_value());
    EXPECT_EQ(empty_var.error().code, ErrorCode::empty_input);

    const auto eq_ddof = agxx::math::variance(data, data.size());
    ASSERT_FALSE(eq_ddof.has_value());
    EXPECT_EQ(eq_ddof.error().code, ErrorCode::insufficient_data);

    const auto gt_ddof = agxx::math::variance(data, data.size() + 1);
    ASSERT_FALSE(gt_ddof.has_value());
    EXPECT_EQ(gt_ddof.error().code, ErrorCode::insufficient_data);
}

TEST(MathStatsTest, VarianceNumericalStabilityAndNaN) {
    const std::vector<double> shifted{1e9, 1e9 + 1.0, 1e9 + 2.0};
    const auto var_shifted = agxx::math::variance(shifted, 1);
    ASSERT_TRUE(var_shifted.has_value());
    EXPECT_NEAR(*var_shifted, 1.0, 1e-9);

    const auto sd_shifted = agxx::math::stddev(shifted, 1);
    ASSERT_TRUE(sd_shifted.has_value());
    EXPECT_NEAR(*sd_shifted, 1.0, 1e-9);

    const std::vector<double> constant{1e9, 1e9, 1e9, 1e9};
    const auto var_const = agxx::math::variance(constant, 1);
    ASSERT_TRUE(var_const.has_value());
    EXPECT_DOUBLE_EQ(*var_const, 0.0);

    const auto sd_const = agxx::math::stddev(constant, 1);
    ASSERT_TRUE(sd_const.has_value());
    EXPECT_DOUBLE_EQ(*sd_const, 0.0);

    const std::vector<double> with_nan{1.0, nan, 3.0};
    const auto var_nan = agxx::math::variance(with_nan, 1);
    ASSERT_TRUE(var_nan.has_value());
    EXPECT_TRUE(std::isnan(*var_nan));

    const auto sd_nan = agxx::math::stddev(with_nan, 1);
    ASSERT_TRUE(sd_nan.has_value());
    EXPECT_TRUE(std::isnan(*sd_nan));
}

TEST(MathStatsTest, CovarianceNormalAndInvalid) {
    const std::vector<double> x{1.0, 2.0, 3.0, 4.0};
    const std::vector<double> y{2.0, 4.0, 6.0, 8.0};
    const std::vector<double> z{8.0, 6.0, 4.0, 2.0};

    const auto cov_sample = agxx::math::covariance(x, y, 1);
    ASSERT_TRUE(cov_sample.has_value());
    EXPECT_NEAR(*cov_sample, 10.0 / 3.0, 1e-12);

    const auto cov_pop = agxx::math::covariance(x, y, 0);
    ASSERT_TRUE(cov_pop.has_value());
    EXPECT_NEAR(*cov_pop, 2.5, 1e-12);

    const auto cov_neg = agxx::math::covariance(x, z, 1);
    ASSERT_TRUE(cov_neg.has_value());
    EXPECT_NEAR(*cov_neg, -10.0 / 3.0, 1e-12);

    const std::vector<double> shifted_x{1e9 + 1.0, 1e9 + 2.0, 1e9 + 3.0};
    const std::vector<double> shifted_y{1e9 + 2.0, 1e9 + 4.0, 1e9 + 6.0};
    const auto cov_shifted = agxx::math::covariance(shifted_x, shifted_y, 1);
    ASSERT_TRUE(cov_shifted.has_value());
    EXPECT_NEAR(*cov_shifted, 2.0, 1e-9);

    const auto mismatch = agxx::math::covariance(x, std::vector<double>{1.0, 2.0}, 1);
    ASSERT_FALSE(mismatch.has_value());
    EXPECT_EQ(mismatch.error().code, ErrorCode::size_mismatch);

    const auto insuff =
        agxx::math::covariance(std::vector<double>{1.0}, std::vector<double>{2.0}, 1);
    ASSERT_FALSE(insuff.has_value());
    EXPECT_EQ(insuff.error().code, ErrorCode::insufficient_data);

    const auto empty = agxx::math::covariance(std::vector<double>{}, std::vector<double>{}, 0);
    ASSERT_FALSE(empty.has_value());
    EXPECT_EQ(empty.error().code, ErrorCode::empty_input);
}

TEST(MathStatsTest, CorrelationNormalZeroVarianceAndInvalid) {
    const std::vector<double> x{1.0, 2.0, 3.0, 4.0};
    const std::vector<double> y{2.0, 4.0, 6.0, 8.0};
    const std::vector<double> neg{-2.0, -4.0, -6.0, -8.0};
    const std::vector<double> constant{5.0, 5.0, 5.0, 5.0};

    const auto pos = agxx::math::correlation(x, y);
    ASSERT_TRUE(pos.has_value());
    EXPECT_NEAR(*pos, 1.0, 1e-12);

    const auto negative = agxx::math::correlation(x, neg);
    ASSERT_TRUE(negative.has_value());
    EXPECT_NEAR(*negative, -1.0, 1e-12);

    const auto zero_var_one = agxx::math::correlation(x, constant);
    ASSERT_TRUE(zero_var_one.has_value());
    EXPECT_TRUE(std::isnan(*zero_var_one));

    const auto zero_var_both = agxx::math::correlation(constant, constant);
    ASSERT_TRUE(zero_var_both.has_value());
    EXPECT_TRUE(std::isnan(*zero_var_both));

    const std::vector<double> ortho_x{1.0, -1.0, 1.0, -1.0};
    const std::vector<double> ortho_y{1.0, 1.0, -1.0, -1.0};
    const auto ortho = agxx::math::correlation(ortho_x, ortho_y);
    ASSERT_TRUE(ortho.has_value());
    EXPECT_NEAR(*ortho, 0.0, 1e-12);

    const std::vector<double> huge_x{1e200, 2e200, 3e200};
    const std::vector<double> huge_y{2e200, 4e200, 6e200};
    const auto huge = agxx::math::correlation(huge_x, huge_y);
    ASSERT_TRUE(huge.has_value());
    EXPECT_NEAR(*huge, 1.0, 1e-12);

    const auto with_nan = agxx::math::correlation(std::vector<double>{1.0, nan, 3.0},
                                                  std::vector<double>{2.0, 4.0, 6.0});
    ASSERT_TRUE(with_nan.has_value());
    EXPECT_TRUE(std::isnan(*with_nan));

    const auto mismatch = agxx::math::correlation(x, std::vector<double>{1.0}, 1);
    ASSERT_FALSE(mismatch.has_value());
    EXPECT_EQ(mismatch.error().code, ErrorCode::size_mismatch);

    const auto insuff =
        agxx::math::correlation(std::vector<double>{1.0}, std::vector<double>{2.0}, 1);
    ASSERT_FALSE(insuff.has_value());
    EXPECT_EQ(insuff.error().code, ErrorCode::insufficient_data);

    const auto empty = agxx::math::correlation(std::vector<double>{}, std::vector<double>{}, 0);
    ASSERT_FALSE(empty.has_value());
    EXPECT_EQ(empty.error().code, ErrorCode::empty_input);
}

TEST(MathStatsTest, MinMaxAndMinmax) {
    const std::vector<double> values{3.0, -5.0, 2.0, 10.0, -1.0};
    const auto lo_res = agxx::math::min(values);
    const auto hi_res = agxx::math::max(values);
    const auto mm_res = agxx::math::minmax(values);
    ASSERT_TRUE(lo_res.has_value());
    ASSERT_TRUE(hi_res.has_value());
    ASSERT_TRUE(mm_res.has_value());
    EXPECT_DOUBLE_EQ(*lo_res, -5.0);
    EXPECT_DOUBLE_EQ(*hi_res, 10.0);
    EXPECT_DOUBLE_EQ(mm_res->first, -5.0);
    EXPECT_DOUBLE_EQ(mm_res->second, 10.0);

    const std::vector<double> single{7.0};
    const auto s_lo = agxx::math::min(single);
    const auto s_hi = agxx::math::max(single);
    const auto s_mm = agxx::math::minmax(single);
    ASSERT_TRUE(s_lo.has_value());
    ASSERT_TRUE(s_hi.has_value());
    ASSERT_TRUE(s_mm.has_value());
    EXPECT_DOUBLE_EQ(*s_lo, 7.0);
    EXPECT_DOUBLE_EQ(*s_hi, 7.0);
    EXPECT_DOUBLE_EQ(s_mm->first, 7.0);
    EXPECT_DOUBLE_EQ(s_mm->second, 7.0);

    const std::vector<double> with_nan{1.0, nan, 2.0};
    const auto n_lo = agxx::math::min(with_nan);
    const auto n_hi = agxx::math::max(with_nan);
    const auto n_mm = agxx::math::minmax(with_nan);
    ASSERT_TRUE(n_lo.has_value());
    ASSERT_TRUE(n_hi.has_value());
    ASSERT_TRUE(n_mm.has_value());
    EXPECT_TRUE(std::isnan(*n_lo));
    EXPECT_TRUE(std::isnan(*n_hi));
    EXPECT_TRUE(std::isnan(n_mm->first));
    EXPECT_TRUE(std::isnan(n_mm->second));

    const auto empty_min = agxx::math::min(std::vector<double>{});
    const auto empty_max = agxx::math::max(std::vector<double>{});
    const auto empty_mm = agxx::math::minmax(std::vector<double>{});
    ASSERT_FALSE(empty_min.has_value());
    ASSERT_FALSE(empty_max.has_value());
    ASSERT_FALSE(empty_mm.has_value());
    EXPECT_EQ(empty_min.error().code, ErrorCode::empty_input);
    EXPECT_EQ(empty_max.error().code, ErrorCode::empty_input);
    EXPECT_EQ(empty_mm.error().code, ErrorCode::empty_input);
}

TEST(MathVectorOpsTest, Dot) {
    const auto empty = agxx::math::dot(std::vector<double>{}, std::vector<double>{});
    ASSERT_TRUE(empty.has_value());
    EXPECT_DOUBLE_EQ(*empty, 0.0);

    const auto res =
        agxx::math::dot(std::vector<double>{1.0, 2.0, 3.0}, std::vector<double>{4.0, -5.0, 6.0});
    ASSERT_TRUE(res.has_value());
    EXPECT_DOUBLE_EQ(*res, 12.0);

    const auto mismatch = agxx::math::dot(std::vector<double>{1.0, 2.0}, std::vector<double>{1.0});
    ASSERT_FALSE(mismatch.has_value());
    EXPECT_EQ(mismatch.error().code, ErrorCode::size_mismatch);
}

TEST(MathVectorOpsTest, NormOverflowAndUnderflowSafe) {
    const double inf = std::numeric_limits<double>::infinity();

    EXPECT_DOUBLE_EQ(agxx::math::norm(std::vector<double>{}), 0.0);
    EXPECT_DOUBLE_EQ(agxx::math::norm(std::vector<double>{0.0, 0.0, 0.0}), 0.0);
    EXPECT_NEAR(agxx::math::norm(std::vector<double>{3.0, -4.0}), 5.0, 1e-12);
    EXPECT_TRUE(approx_equal(agxx::math::norm(std::vector<double>{3e200, 4e200}), 5e200));
    EXPECT_TRUE(approx_equal(agxx::math::norm(std::vector<double>{3e-200, 4e-200}), 5e-200, 0.0));
    EXPECT_TRUE(std::isinf(agxx::math::norm(std::vector<double>{1.0, -inf})));
    EXPECT_TRUE(std::isnan(agxx::math::norm(std::vector<double>{1.0, nan})));
    EXPECT_TRUE(std::isnan(agxx::math::norm(std::vector<double>{inf, nan})));
}

TEST(MathVectorOpsTest, AddSubtractScaleMultiply) {
    const std::vector<double> a{1.0, 2.0, 3.0};
    const std::vector<double> b{4.0, -1.0, 2.0};
    const std::vector<double> short_vec{1.0};

    const auto sum = agxx::math::add(a, b);
    ASSERT_TRUE(sum.has_value());
    EXPECT_EQ(*sum, (std::vector<double>{5.0, 1.0, 5.0}));

    const auto diff = agxx::math::subtract(a, b);
    ASSERT_TRUE(diff.has_value());
    EXPECT_EQ(*diff, (std::vector<double>{-3.0, 3.0, 1.0}));

    EXPECT_EQ(agxx::math::scale(a, -2.0), (std::vector<double>{-2.0, -4.0, -6.0}));

    const auto prod = agxx::math::multiply(a, b);
    ASSERT_TRUE(prod.has_value());
    EXPECT_EQ(*prod, (std::vector<double>{4.0, -2.0, 6.0}));

    const auto empty_add = agxx::math::add(std::vector<double>{}, std::vector<double>{});
    const auto empty_sub = agxx::math::subtract(std::vector<double>{}, std::vector<double>{});
    const auto empty_mul = agxx::math::multiply(std::vector<double>{}, std::vector<double>{});
    ASSERT_TRUE(empty_add.has_value());
    ASSERT_TRUE(empty_sub.has_value());
    ASSERT_TRUE(empty_mul.has_value());
    EXPECT_TRUE(empty_add->empty());
    EXPECT_TRUE(empty_sub->empty());
    EXPECT_TRUE(empty_mul->empty());
    EXPECT_TRUE(agxx::math::scale(std::vector<double>{}, 3.0).empty());

    const auto add_err = agxx::math::add(a, short_vec);
    const auto sub_err = agxx::math::subtract(a, short_vec);
    const auto mul_err = agxx::math::multiply(a, short_vec);
    ASSERT_FALSE(add_err.has_value());
    ASSERT_FALSE(sub_err.has_value());
    ASSERT_FALSE(mul_err.has_value());
    EXPECT_EQ(add_err.error().code, ErrorCode::size_mismatch);
    EXPECT_EQ(sub_err.error().code, ErrorCode::size_mismatch);
    EXPECT_EQ(mul_err.error().code, ErrorCode::size_mismatch);
}

} // namespace

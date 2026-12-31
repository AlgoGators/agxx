#include "agxx/common/concepts.hpp"
#include "agxx/common/constants.hpp"
#include "agxx/common/error.hpp"
#include "agxx/common/types.hpp"

#include <array>
#include <cmath>
#include <cstdint>
#include <gtest/gtest.h>
#include <limits>
#include <list>
#include <span>
#include <string>
#include <string_view>
#include <type_traits>
#include <vector>

namespace {

using agxx::common::approx_equal;
using agxx::common::e;
using agxx::common::Error;
using agxx::common::ErrorCode;
using agxx::common::Expected;
using agxx::common::FloatingPoint;
using agxx::common::Index;
using agxx::common::is_finite;
using agxx::common::nan;
using agxx::common::Numeric;
using agxx::common::pi;
using agxx::common::Real;
using agxx::common::RealRange;
using agxx::common::RealSpanConvertible;
using agxx::common::Size;
using agxx::common::sqrt2;
using agxx::common::Symbol;
using agxx::common::Timestamp;
using agxx::common::to_string;
using agxx::common::trading_days_per_year;

static_assert(std::is_same_v<Real, double>);
static_assert(std::is_same_v<Index, std::size_t>);
static_assert(std::is_same_v<Size, std::size_t>);
static_assert(std::is_same_v<Expected<int>, std::expected<int, Error>>);

static_assert(Numeric<int>);
static_assert(Numeric<std::int64_t>);
static_assert(Numeric<float>);
static_assert(Numeric<double>);
static_assert(!Numeric<bool>);
static_assert(!Numeric<std::string>);

static_assert(FloatingPoint<float>);
static_assert(FloatingPoint<double>);
static_assert(FloatingPoint<long double>);
static_assert(!FloatingPoint<int>);
static_assert(!FloatingPoint<bool>);

static_assert(RealRange<std::vector<double>>);
static_assert(RealRange<std::array<double, 4>>);
static_assert(RealRange<std::span<const double>>);
static_assert(RealRange<std::span<double>>);
static_assert(RealRange<std::list<double>>);
static_assert(!RealRange<std::vector<int>>);
static_assert(!RealRange<std::vector<float>>);
static_assert(!RealRange<double>);

static_assert(RealSpanConvertible<std::vector<double>>);
static_assert(RealSpanConvertible<const std::vector<double>&>);
static_assert(RealSpanConvertible<std::array<double, 4>>);
static_assert(RealSpanConvertible<std::span<const double>>);
static_assert(RealSpanConvertible<std::span<double>>);
static_assert(RealSpanConvertible<double[4]>);
static_assert(!RealSpanConvertible<std::list<double>>);
static_assert(!RealSpanConvertible<std::vector<int>>);
static_assert(!RealSpanConvertible<std::vector<float>>);
static_assert(!RealSpanConvertible<double>);

static_assert(!std::is_convertible_v<std::int64_t, Timestamp>);
static_assert(!std::is_convertible_v<std::string, Symbol>);
static_assert(!std::is_convertible_v<std::string_view, Symbol>);
static_assert(!std::is_convertible_v<const char*, Symbol>);
static_assert(!std::is_constructible_v<Symbol, std::nullptr_t>);

TEST(CommonErrorTest, ErrorComparisonAndToString) {
    constexpr Error e1{ErrorCode::empty_input, "input is empty"};
    constexpr Error e2{ErrorCode::empty_input, "input is empty"};
    constexpr Error e3{ErrorCode::size_mismatch, "sizes differ"};

    static_assert(e1 == e2);
    static_assert(e1 != e3);
    static_assert(to_string(ErrorCode::invalid_argument) == "invalid_argument");
    static_assert(to_string(ErrorCode::empty_input) == "empty_input");
    static_assert(to_string(ErrorCode::size_mismatch) == "size_mismatch");
    static_assert(to_string(ErrorCode::invalid_window) == "invalid_window");
    static_assert(to_string(ErrorCode::invalid_period) == "invalid_period");
    static_assert(to_string(ErrorCode::insufficient_data) == "insufficient_data");
    static_assert(to_string(ErrorCode::domain_error) == "domain_error");

    const Expected<int> ok{42};
    const Expected<int> err{std::unexpected(e1)};
    ASSERT_TRUE(ok.has_value());
    EXPECT_EQ(*ok, 42);
    ASSERT_FALSE(err.has_value());
    EXPECT_EQ(err.error(), e1);
}

TEST(CommonTypesTest, TimestampComparisonsAndArithmetic) {
    constexpr Timestamp zero;
    constexpr Timestamp t1{1'000};
    constexpr Timestamp t2{2'500};

    static_assert(zero.nanoseconds() == 0);
    static_assert(t1 < t2);
    static_assert(t2 > t1);
    static_assert(t1 != t2);
    static_assert(t1 == Timestamp{1'000});
    static_assert((t2 - t1) == 1'500);
    static_assert((t1 + 500).nanoseconds() == 1'500);
    static_assert((t2 - 500).nanoseconds() == 2'000);

    Timestamp mutable_ts{100};
    mutable_ts += 50;
    EXPECT_EQ(mutable_ts.nanoseconds(), 150);
    mutable_ts -= 25;
    EXPECT_EQ(mutable_ts.nanoseconds(), 125);
}

TEST(CommonTypesTest, SymbolConstructionViewAndComparisons) {
    const Symbol empty_sym;
    EXPECT_TRUE(empty_sym.empty());
    EXPECT_EQ(empty_sym.view(), "");

    const char* null_cstr = nullptr;
    const Symbol from_null{null_cstr};
    EXPECT_TRUE(from_null.empty());

    const Symbol from_cstr{"AAPL"};
    const Symbol from_view{std::string_view{"MSFT"}};
    const Symbol from_str{std::string{"AAPL"}};

    EXPECT_FALSE(from_cstr.empty());
    EXPECT_EQ(from_cstr.view(), "AAPL");
    EXPECT_EQ(from_view.view(), "MSFT");
    EXPECT_EQ(from_cstr, from_str);
    EXPECT_NE(from_cstr, from_view);
    EXPECT_LT(from_cstr, from_view);
    EXPECT_GT(from_view, from_cstr);
}

TEST(CommonConstantsTest, ConstantValues) {
    EXPECT_NEAR(pi, 3.14159265358979323846, 1e-15);
    EXPECT_NEAR(e, 2.71828182845904523536, 1e-15);
    EXPECT_NEAR(sqrt2, 1.41421356237309504880, 1e-15);
    EXPECT_DOUBLE_EQ(trading_days_per_year, 252.0);
    EXPECT_TRUE(std::isnan(nan));
}

TEST(CommonConstantsTest, IsFinite) {
    const double inf = std::numeric_limits<double>::infinity();
    EXPECT_TRUE(is_finite(0.0));
    EXPECT_TRUE(is_finite(-42.5));
    EXPECT_FALSE(is_finite(nan));
    EXPECT_FALSE(is_finite(inf));
    EXPECT_FALSE(is_finite(-inf));
}

TEST(CommonConstantsTest, ApproxEqual) {
    const double inf = std::numeric_limits<double>::infinity();

    EXPECT_TRUE(approx_equal(1.0, 1.0));
    EXPECT_TRUE(approx_equal(0.0, -0.0));
    EXPECT_TRUE(approx_equal(1.0, 1.0 + 1e-13));
    EXPECT_TRUE(approx_equal(1e9, 1e9 + 0.5));
    EXPECT_FALSE(approx_equal(1.0, 1.0 + 1e-6));
    EXPECT_FALSE(approx_equal(nan, nan));
    EXPECT_FALSE(approx_equal(nan, 0.0));
    EXPECT_TRUE(approx_equal(inf, inf));
    EXPECT_TRUE(approx_equal(-inf, -inf));
    EXPECT_FALSE(approx_equal(inf, -inf));
    EXPECT_FALSE(approx_equal(inf, 1e308));
    EXPECT_FALSE(approx_equal(1e308, -1e308));
    EXPECT_TRUE(approx_equal(1.0, 1.05, 0.1, 0.0));
    EXPECT_FALSE(approx_equal(1.0, 1.05, 0.01, 0.0));
    EXPECT_TRUE(approx_equal(100.0, 100.05, 0.0, 1e-3));
    EXPECT_FALSE(approx_equal(1.0, 1.0, -1e-9, 1e-9));
    EXPECT_FALSE(approx_equal(1.0, 1.0, 1e-9, -1e-9));
    EXPECT_FALSE(approx_equal(1.0, 1.0, nan, 1e-9));
    EXPECT_FALSE(approx_equal(1.0, 1.0, 1e-9, nan));
}

} // namespace

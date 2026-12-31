#pragma once

#include "agxx/common/types.hpp"

#include <concepts>
#include <ranges>
#include <span>
#include <type_traits>

namespace agxx::common {

template <typename T>
concept Numeric =
    (std::integral<T> || std::floating_point<T>) && !std::same_as<std::remove_cv_t<T>, bool>;

template <typename T>
concept FloatingPoint = std::floating_point<T>;

template <typename R>
concept RealRange =
    std::ranges::range<R> && std::same_as<std::remove_cv_t<std::ranges::range_value_t<R>>, Real>;

template <typename T>
concept RealSpanConvertible =
    std::convertible_to<const std::remove_cvref_t<T>&, std::span<const Real>>;

} // namespace agxx::common

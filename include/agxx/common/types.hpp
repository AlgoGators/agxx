#pragma once

#include <compare>
#include <cstddef>
#include <cstdint>
#include <string>
#include <string_view>
#include <utility>

namespace agxx::common {

using Real = double;
using Index = std::size_t;
using Size = std::size_t;

class Timestamp {
  public:
    constexpr Timestamp() noexcept = default;
    constexpr explicit Timestamp(std::int64_t nanoseconds) noexcept : nanoseconds_{nanoseconds} {}

    [[nodiscard]] constexpr std::int64_t nanoseconds() const noexcept {
        return nanoseconds_;
    }

    [[nodiscard]] friend constexpr std::strong_ordering
    operator<=>(const Timestamp&, const Timestamp&) noexcept = default;
    [[nodiscard]] friend constexpr bool operator==(const Timestamp&,
                                                   const Timestamp&) noexcept = default;

    constexpr Timestamp& operator+=(std::int64_t delta_ns) noexcept {
        nanoseconds_ += delta_ns;
        return *this;
    }

    constexpr Timestamp& operator-=(std::int64_t delta_ns) noexcept {
        nanoseconds_ -= delta_ns;
        return *this;
    }

    [[nodiscard]] friend constexpr Timestamp operator+(Timestamp lhs,
                                                       std::int64_t delta_ns) noexcept {
        lhs += delta_ns;
        return lhs;
    }

    [[nodiscard]] friend constexpr Timestamp operator-(Timestamp lhs,
                                                       std::int64_t delta_ns) noexcept {
        lhs -= delta_ns;
        return lhs;
    }

    [[nodiscard]] friend constexpr std::int64_t operator-(Timestamp lhs, Timestamp rhs) noexcept {
        return lhs.nanoseconds_ - rhs.nanoseconds_;
    }

  private:
    std::int64_t nanoseconds_{0};
};

class Symbol {
  public:
    Symbol() = default;
    explicit Symbol(std::string value) noexcept : value_{std::move(value)} {}
    explicit Symbol(std::string_view value) : value_{value} {}
    explicit Symbol(const char* value) : value_{value != nullptr ? value : ""} {}
    Symbol(std::nullptr_t) = delete;

    [[nodiscard]] std::string_view view() const noexcept {
        return value_;
    }
    [[nodiscard]] bool empty() const noexcept {
        return value_.empty();
    }

    [[nodiscard]] friend auto operator<=>(const Symbol&, const Symbol&) noexcept = default;
    [[nodiscard]] friend bool operator==(const Symbol&, const Symbol&) noexcept = default;

  private:
    std::string value_;
};

} // namespace agxx::common

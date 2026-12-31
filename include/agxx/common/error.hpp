#pragma once

#include <cstdint>
#include <expected>
#include <string_view>

namespace agxx::common {

enum class ErrorCode : std::uint8_t {
    invalid_argument,
    empty_input,
    size_mismatch,
    invalid_window,
    invalid_period,
    insufficient_data,
    domain_error,
};

struct Error {
    ErrorCode code;
    std::string_view message;

    constexpr bool operator==(const Error&) const noexcept = default;
};

[[nodiscard]] constexpr std::string_view to_string(ErrorCode code) noexcept {
    switch (code) {
    case ErrorCode::invalid_argument:
        return "invalid_argument";
    case ErrorCode::empty_input:
        return "empty_input";
    case ErrorCode::size_mismatch:
        return "size_mismatch";
    case ErrorCode::invalid_window:
        return "invalid_window";
    case ErrorCode::invalid_period:
        return "invalid_period";
    case ErrorCode::insufficient_data:
        return "insufficient_data";
    case ErrorCode::domain_error:
        return "domain_error";
    }
    return "unknown_error";
}

template <typename T> using Expected = std::expected<T, Error>;

} // namespace agxx::common

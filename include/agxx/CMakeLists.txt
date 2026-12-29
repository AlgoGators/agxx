set(AGXX_HEADERS
    "${CMAKE_CURRENT_SOURCE_DIR}/common/types.hpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/common/concepts.hpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/common/constants.hpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/common/error.hpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/math/stats.hpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/math/vector_ops.hpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/data/transforms.hpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/data/rolling.hpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/indicators/sma.hpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/indicators/ema.hpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/indicators/volatility.hpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/indicators/rsi.hpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/signals/signals.hpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/finance/returns.hpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/finance/risk.hpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/strategies/strategies.hpp"
)

set(AGXX_SOURCES
    "${PROJECT_SOURCE_DIR}/src/agxx/math/stats.cpp"
    "${PROJECT_SOURCE_DIR}/src/agxx/math/vector_ops.cpp"
    "${PROJECT_SOURCE_DIR}/src/agxx/data/transforms.cpp"
    "${PROJECT_SOURCE_DIR}/src/agxx/data/rolling.cpp"
    "${PROJECT_SOURCE_DIR}/src/agxx/indicators/sma.cpp"
    "${PROJECT_SOURCE_DIR}/src/agxx/indicators/ema.cpp"
    "${PROJECT_SOURCE_DIR}/src/agxx/indicators/volatility.cpp"
    "${PROJECT_SOURCE_DIR}/src/agxx/indicators/rsi.cpp"
    "${PROJECT_SOURCE_DIR}/src/agxx/signals/signals.cpp"
    "${PROJECT_SOURCE_DIR}/src/agxx/finance/returns.cpp"
    "${PROJECT_SOURCE_DIR}/src/agxx/finance/risk.cpp"
    "${PROJECT_SOURCE_DIR}/src/agxx/strategies/strategies.cpp"
)

set(AGXX_EXISTING_HEADERS)
foreach(header IN LISTS AGXX_HEADERS)
    if(EXISTS "${header}")
        list(APPEND AGXX_EXISTING_HEADERS "${header}")
    endif()
endforeach()

if(AGXX_EXISTING_HEADERS)
    target_sources(
        agxx
        PUBLIC
            FILE_SET HEADERS
                FILES ${AGXX_EXISTING_HEADERS}
    )
endif()

set(AGXX_EXISTING_SOURCES)
foreach(source IN LISTS AGXX_SOURCES)
    if(EXISTS "${source}")
        list(APPEND AGXX_EXISTING_SOURCES "${source}")
    endif()
endforeach()

if(AGXX_EXISTING_SOURCES)
    target_sources(agxx PRIVATE ${AGXX_EXISTING_SOURCES})
else()
    set(AGXX_PLACEHOLDER_CPP "${CMAKE_CURRENT_BINARY_DIR}/agxx_placeholder.cpp")
    file(WRITE "${AGXX_PLACEHOLDER_CPP}"
        "namespace agxx::detail { void placeholder() {} }\n")
    target_sources(agxx PRIVATE "${AGXX_PLACEHOLDER_CPP}")
endif()

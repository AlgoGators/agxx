cmake_minimum_required(VERSION 3.28)

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

project(
    agxx
    DESCRIPTION
        "A C++23 quantitative finance library."
    LANGUAGES CXX
    VERSION 0.1.0
)

# Tests
option(
    agxx_BUILD_TESTS
    "
    Enable building tests and test infrastructure.
    Default: ${PROJECT_IS_TOP_LEVEL}. Values: { ON, OFF }.
    "
    ${PROJECT_IS_TOP_LEVEL}
)

add_library(agxx INTERFACE)
add_library(agxx::agxx ALIAS agxx)

target_sources(
    agxx
    PUBLIC
        FILE_SET HEADERS
            BASE_DIRS
                "${CMAKE_CURRENT_SOURCE_DIR}/include"
                "${CMAKE_CURRENT_BINARY_DIR}/include"
)

set_target_properties(
    agxx
    PROPERTIES VERIFY_INTERFACE_HEADER_SETS ${PROJECT_IS_TOP_LEVEL}
)

add_subdirectory(include/agxx)

# Install the library
install(
    TARGETS agxx
    EXPORT agxxTargets
    FILE_SET HEADERS
)

# Generate import target
install(
    EXPORT agxxTargets
    FILE agxxTargets.cmake
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/agxx
    NAMESPACE agxx::
)

# Generate config files
configure_package_config_file(
    "cmake/agxxConfig.cmake.in"
    "${CMAKE_CURRENT_BINARY_DIR}/agxxConfig.cmake"
    INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/agxx #
)
write_basic_package_version_file(
    "${CMAKE_CURRENT_BINARY_DIR}/agxxConfigVersion.cmake"
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY SameMajorVersion
)
install(
    FILES
    "${CMAKE_CURRENT_BINARY_DIR}/agxxConfig.cmake"
    "${CMAKE_CURRENT_BINARY_DIR}/agxxConfigVersion.cmake"
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/agxx
)

if(agxx_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()

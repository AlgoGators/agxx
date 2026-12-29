cmake_minimum_required(VERSION 3.28)

project(
    agxx
    DESCRIPTION "A C++23 quantitative finance library."
    LANGUAGES CXX
    VERSION 0.1.0
)

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(
    agxx_BUILD_TESTS
    "Enable building tests and test infrastructure."
    ${PROJECT_IS_TOP_LEVEL}
)

option(
    agxx_BUILD_EXAMPLES
    "Enable building example executables."
    ${PROJECT_IS_TOP_LEVEL}
)

if(MSVC)
    set(AGXX_WARN_FLAGS /W4)
else()
    set(AGXX_WARN_FLAGS -Wall -Wextra -Wpedantic)
endif()

add_library(agxx STATIC)
add_library(agxx::agxx ALIAS agxx)

target_compile_features(agxx PUBLIC cxx_std_23)
target_compile_options(agxx PRIVATE ${AGXX_WARN_FLAGS})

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

install(
    TARGETS agxx
    EXPORT agxxTargets
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    FILE_SET HEADERS DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

install(
    EXPORT agxxTargets
    FILE agxxTargets.cmake
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/agxx
    NAMESPACE agxx::
)

configure_package_config_file(
    "cmake/agxxConfig.cmake.in"
    "${CMAKE_CURRENT_BINARY_DIR}/agxxConfig.cmake"
    INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/agxx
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
    add_subdirectory(tests/agxx)
endif()

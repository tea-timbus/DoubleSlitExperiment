cmake_minimum_required(VERSION 3.25)
project(DoubleSlitExperiment VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(cmake/Warnings.cmake)
include(cmake/Sanitizers.cmake)
include(cmake/Coverage.cmake)

# Three tiers; each one only depends on the tier below it.
add_subdirectory(maths)     # dse_maths:    depends on nothing
add_subdirectory(services)  # dse_services: depends on dse_maths
add_subdirectory(gui)       # dse_gui:      depends on dse_services

# Unit tests (GoogleTest). Turn off with -DDSE_BUILD_TESTS=OFF.
option(DSE_BUILD_TESTS "Build the unit tests" ON)
if(DSE_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()

include(FetchContent)
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.17.0.zip
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
    SYSTEM # warnings inside GoogleTest headers are not ours to fix
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE) # Windows: same runtime as our code
set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

# GoogleTest 1.17 triggers a new clang 21 warning inside its own code.
# Silence that one warning for GoogleTest only; our code keeps all warnings.
include(CheckCXXCompilerFlag)
check_cxx_compiler_flag(-Wno-character-conversion DSE_HAS_WNO_CHARACTER_CONVERSION)
if(DSE_HAS_WNO_CHARACTER_CONVERSION)
    target_compile_options(gtest PRIVATE -Wno-character-conversion)
    target_compile_options(gtest_main PRIVATE -Wno-character-conversion)
endif()

include(GoogleTest)

# One test program per layer. Each test gets a CTest label, so one layer can be
# run alone, e.g. ctest --test-dir build -L maths
add_subdirectory(maths)
add_subdirectory(services)

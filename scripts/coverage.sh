#!/usr/bin/env bash
# Builds the project with coverage instrumentation, runs all tests and writes
# an HTML coverage report for maths/ and services/ to reports/coverage/.
# Fails if line coverage is below 99 %.
set -euo pipefail
cd "$(dirname "$0")/.."

BUILD_DIR=build-coverage

cmake -S . -B "$BUILD_DIR" -DCMAKE_BUILD_TYPE=Debug \
      -DDSE_ENABLE_COVERAGE=ON -DDSE_ENABLE_SANITIZERS=OFF
cmake --build "$BUILD_DIR" -j
find "$BUILD_DIR" -name '*.gcda' -delete # forget the results of earlier runs
ctest --test-dir "$BUILD_DIR" --output-on-failure

# Apple clang needs llvm-cov in gcov mode; GCC on Linux uses plain gcov.
if [[ "$(uname)" == "Darwin" ]]; then
    GCOV="xcrun llvm-cov gcov"
else
    GCOV="gcov"
fi

rm -rf reports/coverage
mkdir -p reports/coverage
gcovr --root . --gcov-executable "$GCOV" \
      --filter 'maths/' --filter 'services/' \
      --html-details reports/coverage/index.html \
      --txt - \
      --fail-under-line 99

echo "Report written to reports/coverage/index.html"

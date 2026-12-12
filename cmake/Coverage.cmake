# Coverage instrumentation, used by scripts/coverage.sh.
# Off by default: it slows the code down and does not mix with the sanitizers.
option(DSE_ENABLE_COVERAGE "Instrument the code for coverage reports" OFF)

if(DSE_ENABLE_COVERAGE AND NOT MSVC)
    add_compile_options(--coverage -O0)
    add_link_options(--coverage)
endif()

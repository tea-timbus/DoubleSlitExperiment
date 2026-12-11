add_library(dse_maths STATIC
    src/compare.cpp
)
target_include_directories(dse_maths PUBLIC include)
dse_enable_warnings(dse_maths)

# Header-only for now; becomes a STATIC library when the first .cpp is added.
add_library(dse_services INTERFACE)
target_include_directories(dse_services INTERFACE include)
target_link_libraries(dse_services INTERFACE dse_maths)

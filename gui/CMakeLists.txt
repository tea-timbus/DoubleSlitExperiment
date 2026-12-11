add_executable(dse_gui
    src/main.cpp
)
set_target_properties(dse_gui PROPERTIES OUTPUT_NAME double_slit)
target_link_libraries(dse_gui PRIVATE dse_services)
dse_enable_warnings(dse_gui)

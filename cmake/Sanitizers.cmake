# AddressSanitizer + UndefinedBehaviorSanitizer in Debug builds,
# so memory errors and undefined behaviour stop the program right away.
option(DSE_ENABLE_SANITIZERS "Enable ASan and UBSan in Debug builds" ON)

if(DSE_ENABLE_SANITIZERS AND CMAKE_BUILD_TYPE STREQUAL "Debug" AND NOT MSVC)
    add_compile_options(-fsanitize=address,undefined -fno-omit-frame-pointer)
    add_link_options(-fsanitize=address,undefined)
endif()

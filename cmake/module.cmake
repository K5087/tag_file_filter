add_subdirectory(${PROJECT_SOURCE_DIR}/vendor/sqlite SYSTEM)

include(${PROJECT_SOURCE_DIR}/cmake/godot-cpp.cmake)

set(VENDOR_MODULE_FILE
    ${PROJECT_SOURCE_DIR}/module/godot.cppm
    ${PROJECT_SOURCE_DIR}/module/sqlite.cppm
)


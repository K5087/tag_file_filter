add_library(sqlite STATIC sqlite3.c)

target_include_directories(sqlite PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}"
)

set_target_properties(sqlite PROPERTIES POSITION_INDEPENDENT_CODE ON)

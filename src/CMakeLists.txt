target_include_directories(bevel
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
)

target_sources(bevel
    PRIVATE
        main.cpp
)

add_subdirectory(core)
add_subdirectory(gui)
add_subdirectory(util)

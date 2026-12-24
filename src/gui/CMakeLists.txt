target_sources(bevel
    PRIVATE
        main_window.cpp
        translate.cpp
)

add_subdirectory(hierarchy)
add_subdirectory(inspector)
add_subdirectory(viewport)

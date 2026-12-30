target_sources(bevel
    PRIVATE
        main_window.cpp
        separators.cpp
        translate.cpp
)

add_subdirectory(dialogs)
add_subdirectory(hierarchy)
add_subdirectory(inspector)
add_subdirectory(viewport)

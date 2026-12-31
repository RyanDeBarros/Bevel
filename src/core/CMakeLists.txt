target_sources(bevel
    PRIVATE
        clipboard.cpp
        render_context.cpp
)

add_subdirectory(gc)
add_subdirectory(math)
add_subdirectory(media)
add_subdirectory(modifiers)
add_subdirectory(objects)

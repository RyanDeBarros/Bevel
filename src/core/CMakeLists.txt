target_sources(bevel
    PRIVATE
        handle.cpp
        render_context.cpp
)

add_subdirectory(math)
add_subdirectory(media)
add_subdirectory(modifiers)
add_subdirectory(objects)

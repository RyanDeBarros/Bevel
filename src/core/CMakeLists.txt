target_sources(bevel
    PRIVATE
        clipboard.cpp
        document.cpp
        handle.cpp
        render_context.cpp
)

add_subdirectory(math)
add_subdirectory(media)
add_subdirectory(modifiers)
add_subdirectory(objects)

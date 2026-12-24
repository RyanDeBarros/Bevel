cmake_minimum_required(VERSION 3.25)

project(bevel
    VERSION 0.0.1
    LANGUAGES CXX
)

find_package(Qt6 REQUIRED COMPONENTS
    Core
    Gui
    Widgets
    OpenGL
    Svg
)

include(FetchContent)

qt_standard_project_setup()

set(USE_QT6 ON)
set(BUILD_SHARED_LIBS ON)
set(BUILD_TESTING OFF)
set(BUILD_EXAMPLES OFF)
set(BUILD_DOCS OFF)

qt_add_executable(bevel)

set_target_properties(bevel PROPERTIES
    AUTORCC ON
)

target_compile_features(bevel
    PRIVATE
        cxx_std_23
)

target_link_libraries(bevel
    PRIVATE
        Qt6::Core
        Qt6::Gui
        Qt6::Widgets
        Qt6::OpenGL
        Qt6::Svg
)

find_package(Python3 REQUIRED COMPONENTS Interpreter)

include(res/prebuild.cmake)

add_subdirectory(src)

cmake_minimum_required(VERSION 3.25)

project(bevel
    VERSION 0.0.0
    LANGUAGES CXX
)

find_package(Qt6 REQUIRED COMPONENTS
    Core
    Gui
    Widgets
    OpenGL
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
)

find_package(Python3 REQUIRED COMPONENTS Interpreter)

set(STRINGS_JSON "${CMAKE_CURRENT_SOURCE_DIR}/locale/en.json")
set(STRINGS_SCRIPT "${CMAKE_CURRENT_SOURCE_DIR}/tools/strings.py")
set(STRINGS_HEADER "${CMAKE_CURRENT_BINARY_DIR}/generated/locale/en.h")

execute_process(
    COMMAND "${Python3_EXECUTABLE}"
            "${STRINGS_SCRIPT}"
            "${STRINGS_JSON}"
            "${STRINGS_HEADER}"
            --namespace en
            --qt-translate en

    WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"

    RESULT_VARIABLE LOCALE_RESULT
    COMMAND_ERROR_IS_FATAL ANY
    OUTPUT_VARIABLE STRINGS_OUTPUT
    ERROR_VARIABLE STRINGS_ERROR
)

message(STATUS "Generated localization strings")

target_include_directories(bevel
    PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/include"
        "${CMAKE_CURRENT_BINARY_DIR}"
)

target_sources(bevel
    PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/res/bevel.qrc"
        "${LOCALE_HEADER}"
)

add_subdirectory(src)

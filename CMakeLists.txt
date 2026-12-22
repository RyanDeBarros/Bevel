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

set(KEYGEN_SCRIPT "${CMAKE_CURRENT_SOURCE_DIR}/tools/keygen.py")
set(GENERATED_FOLDER "${CMAKE_CURRENT_BINARY_DIR}/generated")

include(cmake/keygen.cmake)

set(LOCALE_CPP "${GENERATED_FOLDER}/strings.cpp")

keygen(
    INPUT_JSON "${CMAKE_CURRENT_SOURCE_DIR}/res/locale/en.json"
    KEYS_H "${GENERATED_FOLDER}/locale/en.h"
    OUTPUT_H "${GENERATED_FOLDER}/strings.h"
    OUTPUT_CPP "${LOCALE_CPP}"
    QRC_PATH ":/locale/en"
    NAMESPACE "en"
    KEY_TYPE "String"
    VALUE_TYPE "QString"
    VALUE_DECLARATION "class QString;"
    OUTPUT_INCLUDE "#include <strings.h>"
    CPP_INCLUDES "#include <QString>" "#include \"util/translate.hpp\""
    VALUE_CTOR "translate"
)

target_include_directories(bevel
    PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/include"
        "${GENERATED_FOLDER}"
)

target_sources(bevel
    PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/res/bevel.qrc"
        "${LOCALE_CPP}"
)

add_subdirectory(src)

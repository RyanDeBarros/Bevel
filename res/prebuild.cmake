include(cmake/keygen.cmake)

set(KEYGEN_SCRIPT "${CMAKE_SOURCE_DIR}/tools/keygen.py")
set(GENERATED_FOLDER "${CMAKE_CURRENT_BINARY_DIR}/generated")

set(LOCALE_CPP "${GENERATED_FOLDER}/strings.cpp")
set(COLORS_CPP "${GENERATED_FOLDER}/colors.cpp")
set(SHEETS_CPP "${GENERATED_FOLDER}/sheets.cpp")

keygen(
    INPUT_JSON "${CMAKE_SOURCE_DIR}/res/locale/en.json"
    KEYS_H "${GENERATED_FOLDER}/locale/en.hpp"
    OUTPUT_H "${GENERATED_FOLDER}/strings.hpp"
    OUTPUT_CPP "${LOCALE_CPP}"
    QRC_PATH ":/locale/en"
    NAMESPACE "en"
    KEY_TYPE "String"
    VALUE_TYPE "QString"
    VALUE_DECLARATION "class QString;"
    OUTPUT_INCLUDE "#include <generated/strings.hpp>"
    CPP_INCLUDES "#include <QString>" "#include \"util/translate.hpp\""
    VALUE_CTOR "bevel::translate"
)

keygen(
    INPUT_JSON "${CMAKE_SOURCE_DIR}/res/styles/dark.json"
    KEYS_H "${GENERATED_FOLDER}/styles/dark.hpp"
    OUTPUT_H "${GENERATED_FOLDER}/colors.hpp"
    OUTPUT_CPP "${COLORS_CPP}"
    QRC_PATH ":/styles/dark"
    NAMESPACE "dark"
    KEY_TYPE "Color"
    VALUE_TYPE "QColor"
    VALUE_DECLARATION "class QColor;"
    OUTPUT_INCLUDE "#include <generated/colors.hpp>"
    CPP_INCLUDES "#include <QColor>" "#include \"util/translate.hpp\""
    VALUE_CTOR "bevel::toColor"
)

keygen(
    INPUT_JSON "${CMAKE_SOURCE_DIR}/res/styles/sheets.json"
    KEYS_H "${GENERATED_FOLDER}/styles/sheets.hpp"
    OUTPUT_H "${GENERATED_FOLDER}/sheets.hpp"
    OUTPUT_CPP "${SHEETS_CPP}"
    QRC_PATH ":/styles/sheets"
    NAMESPACE "sheets"
    KEY_TYPE "StyleSheet"
    VALUE_TYPE "QString"
    VALUE_DECLARATION "class QString;"
    OUTPUT_INCLUDE "#include <generated/sheets.hpp>"
    CPP_INCLUDES "#include <QString>" "#include \"util/translate.hpp\""
    VALUE_CTOR "bevel::retrieveStyleSheet"
)

target_include_directories(bevel
    PRIVATE
        "${CMAKE_CURRENT_BINARY_DIR}"
)

target_sources(bevel
    PRIVATE
        "${CMAKE_SOURCE_DIR}/res/bevel.qrc"
        "${LOCALE_CPP}"
        "${COLORS_CPP}"
        "${SHEETS_CPP}"
)

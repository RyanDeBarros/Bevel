include(cmake/keygen.cmake)

set(KEYGEN_SCRIPT "${CMAKE_SOURCE_DIR}/tools/keygen.py")
set(GENERATED_FOLDER "${CMAKE_CURRENT_BINARY_DIR}/generated")

set(LOCALE_CPP "${GENERATED_FOLDER}/strings.cpp")
set(COLORS_CPP "${GENERATED_FOLDER}/colors.cpp")
set(SHEETS_CPP "${GENERATED_FOLDER}/sheets.cpp")

keygen(
    INPUT_JSON "${CMAKE_SOURCE_DIR}/res/locale/en.json"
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

keygen(
    INPUT_JSON "${CMAKE_SOURCE_DIR}/res/styles/dark.json"
    KEYS_H "${GENERATED_FOLDER}/styles/dark.h"
    OUTPUT_H "${GENERATED_FOLDER}/colors.h"
    OUTPUT_CPP "${COLORS_CPP}"
    QRC_PATH ":/styles/dark"
    NAMESPACE "dark"
    KEY_TYPE "Color"
    VALUE_TYPE "QColor"
    VALUE_DECLARATION "class QColor;"
    OUTPUT_INCLUDE "#include <colors.h>"
    CPP_INCLUDES "#include <QColor>" "#include \"util/translate.hpp\""
    VALUE_CTOR "toColor"
)

keygen(
    INPUT_JSON "${CMAKE_SOURCE_DIR}/res/styles/sheets.json"
    KEYS_H "${GENERATED_FOLDER}/styles/sheets.h"
    OUTPUT_H "${GENERATED_FOLDER}/sheets.h"
    OUTPUT_CPP "${SHEETS_CPP}"
    QRC_PATH ":/styles/sheets"
    NAMESPACE "sheets"
    KEY_TYPE "StyleSheet"
    VALUE_TYPE "QString"
    VALUE_DECLARATION "class QString;"
    OUTPUT_INCLUDE "#include <sheets.h>"
    CPP_INCLUDES "#include <QString>" "#include \"util/translate.hpp\""
    VALUE_CTOR "retrieveStyleSheet"
)

target_include_directories(bevel
    PRIVATE
        "${GENERATED_FOLDER}"
)

target_sources(bevel
    PRIVATE
        "${CMAKE_SOURCE_DIR}/res/bevel.qrc"
        "${LOCALE_CPP}"
        "${COLORS_CPP}"
        "${SHEETS_CPP}"
)

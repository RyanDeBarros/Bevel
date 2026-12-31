include(cmake/keygen.cmake)
include(cmake/unique_keygen.cmake)

set(GENERATED_FOLDER "${CMAKE_CURRENT_BINARY_DIR}/generated")

set(LOCALE_CPP "${GENERATED_FOLDER}/string_decl.cpp")
set(COLORS_CPP "${GENERATED_FOLDER}/color_decl.cpp")
set(SHEETS_CPP "${GENERATED_FOLDER}/sheet_decl.cpp")
set(ICONS_CPP "${GENERATED_FOLDER}/icon_decl.cpp")
set(GUI_STATE_CPP "${GENERATED_FOLDER}/gui_state_decl.cpp")
set(MIME_TYPE_CPP "${GENERATED_FOLDER}/mime_type_decl.cpp")

keygen(
    INPUT_JSON "${CMAKE_SOURCE_DIR}/res/locale/en.json"
    KEYS_H "${GENERATED_FOLDER}/strings.hpp"
    OUTPUT_H "${GENERATED_FOLDER}/string_decl.hpp"
    OUTPUT_CPP "${LOCALE_CPP}"
    QRC_PATH ":/locale/en"
    NAMESPACE "str"
    KEY_TYPE "String"
    VALUE_TYPE "QString"
    VALUE_DECLARATION "class QString;"
    OUTPUT_INCLUDE "#include <generated/string_decl.hpp>"
    CPP_INCLUDES "#include <QString>" "#include \"gui/translate.hpp\""
    VALUE_CTOR "bevel::translate"
)

keygen(
    INPUT_JSON "${CMAKE_SOURCE_DIR}/res/styles/dark.json"
    KEYS_H "${GENERATED_FOLDER}/colors.hpp"
    OUTPUT_H "${GENERATED_FOLDER}/color_decl.hpp"
    OUTPUT_CPP "${COLORS_CPP}"
    QRC_PATH ":/styles/dark"
    NAMESPACE "dark"
    KEY_TYPE "Color"
    VALUE_TYPE "QColor"
    VALUE_DECLARATION "class QColor;"
    OUTPUT_INCLUDE "#include <generated/color_decl.hpp>"
    CPP_INCLUDES "#include <QColor>" "#include \"gui/translate.hpp\""
    VALUE_CTOR "bevel::toColor"
)

keygen(
    INPUT_JSON "${CMAKE_SOURCE_DIR}/res/sheets/sheets.json"
    KEYS_H "${GENERATED_FOLDER}/sheets.hpp"
    OUTPUT_H "${GENERATED_FOLDER}/sheet_decl.hpp"
    OUTPUT_CPP "${SHEETS_CPP}"
    QRC_PATH ":/sheets/sheets"
    NAMESPACE "sheets"
    KEY_TYPE "StyleSheet"
    VALUE_TYPE "QString"
    VALUE_DECLARATION "class QString;"
    OUTPUT_INCLUDE "#include <generated/sheet_decl.hpp>"
    CPP_INCLUDES "#include <QString>" "#include \"gui/translate.hpp\""
    VALUE_CTOR "bevel::retrieveStyleSheet"
)

keygen(
    INPUT_JSON "${CMAKE_SOURCE_DIR}/res/icons/icons.json"
    KEYS_H "${GENERATED_FOLDER}/icons.hpp"
    OUTPUT_H "${GENERATED_FOLDER}/icon_decl.hpp"
    OUTPUT_CPP "${ICONS_CPP}"
    QRC_PATH ":/icons/icons"
    NAMESPACE "icons"
    KEY_TYPE "Icon"
    VALUE_TYPE "QIcon"
    VALUE_DECLARATION "class QIcon;"
    OUTPUT_INCLUDE "#include <generated/icon_decl.hpp>"
    CPP_INCLUDES "#include <QIcon>" "#include \"gui/translate.hpp\""
    VALUE_CTOR "bevel::toIcon"
)

unique_keygen(
    INPUT_JSON "${CMAKE_SOURCE_DIR}/res/config/gui_state.json"
    KEYS_H "${GENERATED_FOLDER}/gui_state.hpp"
    OUTPUT_H "${GENERATED_FOLDER}/gui_state_decl.hpp"
    OUTPUT_CPP "${GUI_STATE_CPP}"
    NAMESPACE "gui_state"
    KEY_TYPE "GuiStateParam"
    OUTPUT_INCLUDE "#include <generated/gui_state_decl.hpp>"
)

unique_keygen(
    INPUT_JSON "${CMAKE_SOURCE_DIR}/res/config/mime_type.json"
    KEYS_H "${GENERATED_FOLDER}/mime_type.hpp"
    OUTPUT_H "${GENERATED_FOLDER}/mime_type_decl.hpp"
    OUTPUT_CPP "${MIME_TYPE_CPP}"
    NAMESPACE "mime"
    KEY_TYPE "MimeType"
    OUTPUT_INCLUDE "#include <generated/mime_type_decl.hpp>"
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
        "${ICONS_CPP}"
        "${GUI_STATE_CPP}"
        "${MIME_TYPE_CPP}"
)

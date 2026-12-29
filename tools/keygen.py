import argparse
import json
from contextlib import contextmanager
from io import StringIO
from pathlib import Path

KEY_PATHS: list[list[str]]
OUTPUT_INCLUDE: str
QRC_PATH: str
NAMESPACE: str
KEY_TYPE: str
VALUE_TYPE: str
VALUE_CTOR: str


def write_tab(canvas: StringIO, tabs: int) -> StringIO:
    canvas.write(' ' * 4 * tabs)
    return canvas


def write_line(canvas: StringIO, tabs: int, line: str):
    write_tab(canvas, tabs).write(line + '\n')


def write_newline(canvas: StringIO):
    write_line(canvas, 0, '')


@contextmanager
def indent(tabs: int):
    yield tabs + 1


@contextmanager
def write_block(canvas: StringIO, tabs: int, header: str, footer: str):
    write_line(canvas, tabs, header)
    write_line(canvas, tabs, '{')

    try:
        with indent(tabs) as inner_tabs:
            yield inner_tabs
    finally:
        write_line(canvas, tabs, '}' + footer)
        write_newline(canvas)


@contextmanager
def write_namespace(canvas: StringIO, tabs: int, namespace: str):
    with write_block(canvas, tabs, f"namespace {namespace}", ''):
        write_newline(canvas)
        yield tabs
        write_newline(canvas)


@contextmanager
def write_struct(canvas: StringIO, struct: str, tabs: int):
    with write_block(canvas, tabs, f"struct {struct}", ';') as inner_tabs:
        yield inner_tabs


def write_key_declaration(canvas: StringIO, tabs: int, data: dict, in_struct: bool, current_key_path: list[str]):
    for key, subdata in data.items():
        if type(subdata) is str:
            val = len(KEY_PATHS) + 1
            KEY_PATHS.append(current_key_path + [key])
            write_line(canvas, tabs, f"{"static" if in_struct else "inline"} const {KEY_TYPE} {key} = {val};")

        elif type(subdata) is dict:
            with write_struct(canvas, key, tabs) as inner_tabs:
                write_key_declaration(canvas, inner_tabs, subdata, True, current_key_path + [key])

        else:
            print(f"Unsupported subdata for key: {key}")
            sys.exit(1)


def write_keys_header(keys_h: Path, data):
    canvas = StringIO()
    tabs = 0
    write_line(canvas, tabs, "/// Generated file\n")
    write_line(canvas, tabs, "#pragma once\n")
    write_line(canvas, tabs, OUTPUT_INCLUDE + '\n')

    with write_namespace(canvas, tabs, NAMESPACE) as inner_tabs:
        write_key_declaration(canvas, inner_tabs, data, False, [])

    keys_h.parent.mkdir(parents=True, exist_ok=True)
    keys_h.write_text(canvas.getvalue(), encoding="utf-8")


def write_output_header(output_h: Path, value_declaration: str):
    canvas = StringIO()
    tabs = 0
    write_line(canvas, tabs, "/// Generated file\n")
    write_line(canvas, tabs, "#pragma once\n")
    write_line(canvas, tabs, value_declaration + '\n')
    write_line(canvas, tabs, "class QString;\n")

    with write_namespace(canvas, tabs, NAMESPACE) as inner_tabs:
        write_line(canvas, inner_tabs, f"using {KEY_TYPE} = size_t;\n")
        write_line(canvas, inner_tabs, f"extern {VALUE_TYPE} load({KEY_TYPE} key);")
        write_line(canvas, inner_tabs, f"extern {VALUE_TYPE} load(const QString& key_path);")

    output_h.parent.mkdir(parents=True, exist_ok=True)
    output_h.write_text(canvas.getvalue(), encoding="utf-8")


def write_list_loader(canvas: StringIO, tabs: int):
    with write_block(canvas, tabs, f"static std::vector<{VALUE_TYPE}> loadList()", '') as inner_tabs:
        write_line(canvas, inner_tabs, f"std::vector<{VALUE_TYPE}> list;")
        write_line(canvas, inner_tabs, f"QFile file(QStringLiteral(\"{QRC_PATH}\"));")
        with write_block(canvas, inner_tabs, "if (!file.open(QIODevice::ReadOnly))", '') as if_tabs:
            write_line(canvas, if_tabs, f"throw std::runtime_error(\"Cannot open \\\"{QRC_PATH}\\\" for reading\");")

        write_line(canvas, inner_tabs, f"QByteArray data = file.readAll();")
        write_line(canvas, inner_tabs, "file.close();")
        write_line(canvas, inner_tabs, "QJsonParseError error;")
        write_line(canvas, inner_tabs, "QJsonDocument doc = QJsonDocument::fromJson(data, &error);")

        write_newline(canvas)
        with write_block(canvas, inner_tabs, "if (error.error != QJsonParseError::NoError)", '') as if_tabs:
            write_line(canvas, if_tabs, f"throw std::runtime_error(\"JSON parsing error in \\\"{QRC_PATH}\\\": \" + error.errorString().toStdString());")

        with write_block(canvas, inner_tabs, "if (!doc.isObject())", '') as if_tabs:
            write_line(canvas, if_tabs, f"throw std::runtime_error(\"JSON root in \\\"{QRC_PATH}\\\" is not an object\");")

        write_line(canvas, inner_tabs, "QJsonObject obj = doc.object();")

        for path in KEY_PATHS:
            accessor = ""
            for key in path:
                accessor += f"[QStringLiteral(\"{key}\")]"
            write_line(canvas, inner_tabs, f"list.push_back({VALUE_CTOR}(obj{accessor}));")

        write_newline(canvas)
        write_line(canvas, inner_tabs, f"return list;")


def write_output_function(canvas: StringIO, tabs: int):
    with write_block(canvas, tabs, f"{VALUE_TYPE} load({KEY_TYPE} key)", '') as inner_tabs:
        write_line(canvas, inner_tabs, "static auto list = loadList();")
        
        with write_block(canvas, inner_tabs, "if (key > 0 && key <= list.size())", '') as if_tabs:
            write_line(canvas, if_tabs, "return list[key - 1];")
            
        write_line(canvas, inner_tabs, "throw std::runtime_error(\"Key out of list range\");")


def write_string_loader(canvas: StringIO, tabs: int):
    with write_block(canvas, tabs, f"{VALUE_TYPE} load(const QString &key_path)", '') as inner_tabs:
        write_line(canvas, inner_tabs, "QStringList parts = key_path.split(QChar('/'));")

        for index, key_path in enumerate(KEY_PATHS):
            expected = ", ".join(f"QStringLiteral({json.dumps(key)})" for key in key_path)

            write_line(canvas, inner_tabs, f"if (parts == QStringList{{{expected}}})")
            write_line(canvas, inner_tabs + 1, f"return load({index + 1});")

        write_newline(canvas)
        write_line(canvas, inner_tabs, 'throw std::out_of_range("Unknown key path: " + key_path.toStdString());')


def write_output_implementation(output_cpp: Path, cpp_includes: str):
    canvas = StringIO()
    tabs = 0

    write_line(canvas, tabs, "/// Generated file\n")
    write_line(canvas, tabs, OUTPUT_INCLUDE + '\n')
    write_line(canvas, tabs, "#include <QFile>\n#include <QJsonDocument>\n#include <QJsonObject>\n#include <QJsonValue>\n#include <QStringList>\n")
    write_line(canvas, tabs, "#include <stdexcept>\n")

    for cpp_include in cpp_includes:
        write_line(canvas, tabs, cpp_include)

    if len(cpp_includes) > 0:
        write_newline(canvas)

    with write_namespace(canvas, tabs, NAMESPACE) as inner_tabs:
        write_list_loader(canvas, inner_tabs)
        write_output_function(canvas, inner_tabs)
        write_string_loader(canvas, inner_tabs)

    output_cpp.parent.mkdir(parents=True, exist_ok=True)
    output_cpp.write_text(canvas.getvalue(), encoding="utf-8")


def main():
    global NAMESPACE
    global OUTPUT_INCLUDE
    global QRC_PATH
    global KEY_TYPE
    global VALUE_TYPE
    global VALUE_CTOR
    global KEY_PATHS

    parser = argparse.ArgumentParser()

    parser.add_argument("--input-json", type=Path, help="Input JSON file")
    parser.add_argument("--keys-h", type=Path, help="Keys C++ header")
    parser.add_argument("--output-h", type=Path, help="Output C++ header")
    parser.add_argument("--output-cpp", type=Path, help="Output C++ implementation")
    parser.add_argument("--qrc-path", type=str, help="Input JSON file as qrc resource path")
    parser.add_argument("--namespace", type=str, help="C++ namespace")
    parser.add_argument("--key-type", type=str, help="Key type")
    parser.add_argument("--value-type", type=str, help="Value type")
    parser.add_argument("--value-declaration", type=str, help="Optional forward declaration for value type in C++ header")
    parser.add_argument("--output-include", type=str, help="Include for generated output in keys C++ header")
    parser.add_argument("--cpp-includes", nargs="*", default=[], help="Additional includes in output C++ implementation")
    parser.add_argument("--value-ctor", type=str, help="Value constructor")

    args = parser.parse_args()

    OUTPUT_INCLUDE = args.output_include
    QRC_PATH = args.qrc_path
    NAMESPACE = args.namespace
    KEY_TYPE = args.key_type
    VALUE_TYPE = args.value_type
    VALUE_CTOR = args.value_ctor

    KEY_PATHS = []

    with args.input_json.open('r', encoding="utf-8") as f:
        data = json.load(f)

    write_keys_header(args.keys_h, data)
    write_output_header(args.output_h, args.value_declaration)
    write_output_implementation(args.output_cpp, args.cpp_includes)


if __name__ == "__main__":
    main()

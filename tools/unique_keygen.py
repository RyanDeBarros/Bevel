import argparse
import json
from contextlib import contextmanager
from io import StringIO
from pathlib import Path

KEY_PATHS: list[list[str]]
OUTPUT_INCLUDE: str
NAMESPACE: str
KEY_TYPE: str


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


def write_key_declaration(canvas: StringIO, tabs: int, data: dict, current_key_path: list[str]):
    for key, subdata in data.items():
        if type(subdata) is list:
            with write_struct(canvas, key, tabs) as inner_tabs:
                for subkey in subdata:
                    val = len(KEY_PATHS) + 1
                    KEY_PATHS.append(current_key_path + [key, subkey])
                    write_line(canvas, inner_tabs, f"static const {KEY_TYPE} {subkey} = {val};")

        elif type(subdata) is dict:
            with write_struct(canvas, key, tabs) as inner_tabs:
                write_key_declaration(canvas, inner_tabs, subdata, current_key_path + [key])

        else:
            raise AssertionError(f"Unsupported subdata for key: {key}")


def write_keys_header(keys_h: Path, data):
    canvas = StringIO()
    tabs = 0
    write_line(canvas, tabs, "/// Generated file\n")
    write_line(canvas, tabs, "#pragma once\n")
    write_line(canvas, tabs, OUTPUT_INCLUDE + '\n')

    with write_namespace(canvas, tabs, NAMESPACE) as inner_tabs:
        write_key_declaration(canvas, inner_tabs, data, [])

    keys_h.parent.mkdir(parents=True, exist_ok=True)
    keys_h.write_text(canvas.getvalue(), encoding="utf-8")


def write_output_header(output_h: Path):
    canvas = StringIO()
    tabs = 0
    write_line(canvas, tabs, "/// Generated file\n")
    write_line(canvas, tabs, "#pragma once\n")
    write_line(canvas, tabs, "class QString;\n")

    with write_namespace(canvas, tabs, NAMESPACE) as inner_tabs:
        write_line(canvas, inner_tabs, f"using {KEY_TYPE} = size_t;\n")
        write_line(canvas, inner_tabs, f"extern QString load({KEY_TYPE} key);")
        write_line(canvas, inner_tabs, "extern QString load(const QString& key_path);")

    output_h.parent.mkdir(parents=True, exist_ok=True)
    output_h.write_text(canvas.getvalue(), encoding="utf-8")


def write_list_loader(canvas: StringIO, tabs: int):
    with write_block(canvas, tabs, "static std::vector<QString> loadList()", '') as inner_tabs:
        write_line(canvas, inner_tabs, "std::vector<QString> list;")

        full_keys: set[str] = set()
        for path in KEY_PATHS:
            full_key = ""
            for i in range(len(path)):
                full_key += f"{path[i]}"
                if i + 1 < len(path):
                    full_key += "."

            if full_key in full_keys:
                raise AssertionError(f'Duplicate key: "{full_key}"')

            write_line(canvas, inner_tabs, f'list.push_back(QStringLiteral("{full_key}"));')

        write_newline(canvas)
        write_line(canvas, inner_tabs, "return list;")


def write_output_function(canvas: StringIO, tabs: int):
    with write_block(canvas, tabs, f"QString load({KEY_TYPE} key)", '') as inner_tabs:
        write_line(canvas, inner_tabs, "static auto list = loadList();")
        
        with write_block(canvas, inner_tabs, "if (key > 0 && key <= list.size())", '') as if_tabs:
            write_line(canvas, if_tabs, "return list[key - 1];")
            
        write_line(canvas, inner_tabs, "throw std::runtime_error(\"Key out of list range\");")


def write_string_loader(canvas: StringIO, tabs: int):
    with write_block(canvas, tabs, "QString load(const QString &key_path)", '') as inner_tabs:
        write_line(canvas, inner_tabs, "QStringList parts = key_path.split(QChar('/'));")

        for index, key_path in enumerate(KEY_PATHS):
            expected = ", ".join(f"QStringLiteral({json.dumps(key)})" for key in key_path)

            write_line(canvas, inner_tabs, f"if (parts == QStringList{{{expected}}})")
            write_line(canvas, inner_tabs + 1, f"return load({index + 1});")

        write_newline(canvas)
        write_line(canvas, inner_tabs, 'throw std::out_of_range("Unknown key path: " + key_path.toStdString());')


def write_output_implementation(output_cpp: Path):
    canvas = StringIO()
    tabs = 0

    write_line(canvas, tabs, "/// Generated file\n")
    write_line(canvas, tabs, OUTPUT_INCLUDE + '\n')
    write_line(canvas, tabs, "#include <QString>\n#include <QStringList>\n")
    write_line(canvas, tabs, "#include <stdexcept>\n")

    with write_namespace(canvas, tabs, NAMESPACE) as inner_tabs:
        write_list_loader(canvas, inner_tabs)
        write_output_function(canvas, inner_tabs)
        write_string_loader(canvas, inner_tabs)

    output_cpp.parent.mkdir(parents=True, exist_ok=True)
    output_cpp.write_text(canvas.getvalue(), encoding="utf-8")


def main():
    global NAMESPACE
    global OUTPUT_INCLUDE
    global KEY_TYPE
    global KEY_PATHS

    parser = argparse.ArgumentParser()

    parser.add_argument("--input-json", type=Path, help="Input JSON file")
    parser.add_argument("--keys-h", type=Path, help="Keys C++ header")
    parser.add_argument("--output-h", type=Path, help="Output C++ header")
    parser.add_argument("--output-cpp", type=Path, help="Output C++ implementation")
    parser.add_argument("--namespace", type=str, help="C++ namespace")
    parser.add_argument("--key-type", type=str, help="Key type")
    parser.add_argument("--output-include", type=str, help="Include for generated output in keys C++ header")

    args = parser.parse_args()

    OUTPUT_INCLUDE = args.output_include
    NAMESPACE = args.namespace
    KEY_TYPE = args.key_type

    KEY_PATHS = []

    with args.input_json.open('r', encoding="utf-8") as f:
        data = json.load(f)

    write_keys_header(args.keys_h, data)
    write_output_header(args.output_h)
    write_output_implementation(args.output_cpp)


if __name__ == "__main__":
    main()

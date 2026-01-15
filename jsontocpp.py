import json
import sys
from pathlib import Path

FIELDS = [
    ("sklId", "int"),
    ("sklName", "const char*"),
    ("cat1", "const char*"),
    ("cat2", "const char*"),
    ("cat3", "const char*"),
    ("value3", "int"),
]

def cpp_string(s: str) -> str:
    if s is None:
        return '""'

    return (
        '"' +
        s.replace('\\', '\\\\')
         .replace('"', '\\"')
         .replace('\r', '')
         .replace('\n', '\\n')
         .replace('\t', '\\t') +
        '"'
    )

def main():
    if len(sys.argv) < 2:
        print("Usage: json_to_skill_cpp.py skill_data.json [output.hpp]")
        sys.exit(1)

    in_path = Path(sys.argv[1])
    out_path = Path(sys.argv[2]) if len(sys.argv) >= 3 else None

    with in_path.open("r", encoding="utf-8") as f:
        data = json.load(f)

    assert isinstance(data, list), "JSON root must be an array"

    lines = []
    lines.append("#pragma once")
    lines.append("#include <array>")
    lines.append("#include <string>")
    lines.append("")
    lines.append("struct Skill {")
    for name, ctype in FIELDS:
        lines.append(f"    {ctype} {name};")
    lines.append("};")
    lines.append("")
    lines.append(f"inline constexpr std::array<Skill, {len(data)}> gSkills {{")
    lines.append("    {")
    for entry in data:
        lines.append("        {")
        for name, ctype in FIELDS:
            val = entry.get(name)
            if ctype == "int":
                lines.append(f"            {int(val)},")
            else:
                lines.append(f"            {cpp_string(val)},")
        lines.append("        },")
    lines.append("    }")
    lines.append("};")

    output = "\n".join(lines)

    if out_path:
        out_path.write_text(output, encoding="utf-8")
    else:
        print(output)

if __name__ == "__main__":
    main()

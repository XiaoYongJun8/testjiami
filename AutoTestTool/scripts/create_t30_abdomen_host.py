#!/usr/bin/env python3
"""Create T30 abdomen host test UI from pelvic host template."""
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent

REPLACEMENTS = [
    ("T30PelvicHostTest", "T30AbdomenHostTest"),
    ("T30PELVICHOSTTEST", "T30ABDOMENHOSTTEST"),
    ("t30pelvichosttest", "t30abdomenhosttest"),
    ("slot_ShowT30PelvicHostTest", "slot_ShowT30AbdomenHostTest"),
    ("PlatFormProductType_T30PelvicHost", "PlatFormProductType_T30AbdomenHost"),
    ("T30盆底主机上位机", "T30腹部主机上位机"),
    ("signal_StartT30PelvicHostTest", "signal_StartT30AbdomenHostTest"),
    ("pT30PelvicHostTestWidget", "pT30AbdomenHostTestWidget"),
]

OTA_ADD = " || SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_T30AbdomenHost"

def read_text(path: Path) -> str:
    return path.read_text(encoding="utf-8-sig", errors="replace")

def write_text(path: Path, text: str) -> None:
    encoding = "utf-8" if path.suffix == ".pro" else "utf-8-sig"
    path.write_text(text, encoding=encoding, newline="\r\n")

def apply_replacements(text: str) -> str:
    for old, new in REPLACEMENTS:
        text = text.replace(old, new)
    return text

def create_abdomen_files() -> None:
    pairs = [
        ("t30pelvichosttest.ui", "t30abdomenhosttest.ui"),
        ("t30pelvichosttest.h", "t30abdomenhosttest.h"),
        ("t30pelvichosttest.cpp", "t30abdomenhosttest.cpp"),
    ]
    for src_name, dst_name in pairs:
        src = ROOT / src_name
        dst = ROOT / dst_name
        write_text(dst, apply_replacements(read_text(src)))
        print(f"Created {dst_name}")

def patch_pro() -> None:
    path = ROOT / "AutoTestTool.pro"
    text = read_text(path)
    if "t30abdomenhosttest.cpp" not in text:
        text = text.replace(
            "    t30pelvichosttest.cpp \\\n",
            "    t30pelvichosttest.cpp \\\n    t30abdomenhosttest.cpp \\\n",
        )
        text = text.replace(
            "    t30pelvichosttest.h \\\n",
            "    t30pelvichosttest.h \\\n    t30abdomenhosttest.h \\\n",
        )
        text = text.replace(
            "    t30pelvichosttest.ui \\\n",
            "    t30pelvichosttest.ui \\\n    t30abdomenhosttest.ui \\\n",
        )
        write_text(path, text)
        print("Patched AutoTestTool.pro")

def patch_mainwindow_h() -> None:
    path = ROOT / "mainwindow.h"
    text = read_text(path)
    if "t30abdomenhosttest.h" not in text:
        text = text.replace(
            '#include "t30pelvichosttest.h"\n',
            '#include "t30pelvichosttest.h"\n#include "t30abdomenhosttest.h"\n',
        )
        text = text.replace(
            "    void signal_StartT30PelvicHostTest();\n",
            "    void signal_StartT30PelvicHostTest();\n    void signal_StartT30AbdomenHostTest();\n",
        )
        text = text.replace(
            "    T30PelvicHostTest* pT30PelvicHostTestWidget;\n",
            "    T30PelvicHostTest* pT30PelvicHostTestWidget;\n    T30AbdomenHostTest* pT30AbdomenHostTestWidget;\n",
        )
        write_text(path, text)
        print("Patched mainwindow.h")

def patch_mainwindow_cpp() -> None:
    path = ROOT / "mainwindow.cpp"
    text = read_text(path)
    if "pT30AbdomenHostTestWidget" not in text:
        text = text.replace(
            "    pT30PelvicHostTestWidget = T30PelvicHostTest::GetInstance();\n",
            "    pT30PelvicHostTestWidget = T30PelvicHostTest::GetInstance();\n"
            "    pT30AbdomenHostTestWidget = T30AbdomenHostTest::GetInstance();\n",
        )
        text = text.replace(
            '    connect(this, SIGNAL(signal_StartT30PelvicHostTest()), pT30PelvicHostTestWidget, SLOT(slot_ShowT30PelvicHostTest()));\n',
            '    connect(this, SIGNAL(signal_StartT30PelvicHostTest()), pT30PelvicHostTestWidget, SLOT(slot_ShowT30PelvicHostTest()));\n'
            '    connect(this, SIGNAL(signal_StartT30AbdomenHostTest()), pT30AbdomenHostTestWidget, SLOT(slot_ShowT30AbdomenHostTest()));\n',
        )

    old_abdomen = (
        '    if(itemname.contains("腹部主机")){\n'
        '        LogInfo("%s",itemname.toUtf8().constData());\n'
        '        SYSCOMMONINTERFACE::xPlatFormProductType = SYSCOMMONINTERFACE::PlatFormProductType_T30AbdomenHost;\n'
        '    }\n'
    )
    new_abdomen = (
        '    if(itemname.contains("T30") && itemname.contains("腹部主机")){\n'
        '        LogInfo("%s",itemname.toUtf8().constData());\n'
        '        SYSCOMMONINTERFACE::xPlatFormProductType = SYSCOMMONINTERFACE::PlatFormProductType_T30AbdomenHost;\n'
        '        emit signal_StartT30AbdomenHostTest();\n'
        '        return;\n'
        '    }\n'
    )
    if old_abdomen in text:
        text = text.replace(old_abdomen, new_abdomen)
    elif "signal_StartT30AbdomenHostTest" not in text:
        raise RuntimeError("Could not find abdomen host branch in mainwindow.cpp")

    write_text(path, text)
    print("Patched mainwindow.cpp")

def patch_ota_files() -> None:
    pelvic = "PlatFormProductType_T30PelvicHost"
    for rel in [
        "SystemService/otaprocess.cpp",
        "SystemService/hexfileparser.cpp",
        "diffproducttest.cpp",
    ]:
        path = ROOT / rel
        text = read_text(path)
        if "PlatFormProductType_T30AbdomenHost" in text:
            print(f"Already patched {rel}")
            continue
        marker = f"|| SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::{pelvic}"
        if marker not in text:
            marker = f"== SYSCOMMONINTERFACE::{pelvic}"
            if marker not in text:
                raise RuntimeError(f"Could not find pelvic marker in {rel}")
            text = text.replace(
                marker,
                marker + OTA_ADD,
            )
        else:
            text = text.replace(marker, marker + OTA_ADD)
        write_text(path, text)
        print(f"Patched {rel}")

def main() -> None:
    create_abdomen_files()
    patch_pro()
    patch_mainwindow_h()
    patch_mainwindow_cpp()
    patch_ota_files()
    print("Done.")

if __name__ == "__main__":
    main()

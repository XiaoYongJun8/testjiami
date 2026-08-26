#!/usr/bin/env python3
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent

PRO_SNIPPETS = [
    ("    SystemService/EmgSignalProcessor.cpp \\\n", "    SystemService/T30EmgRawDataRecorder.cpp \\\n    SystemService/EmgSignalProcessor.cpp \\\n"),
    ("    SystemService/EmgSignalProcessor.h \\\n", "    SystemService/T30EmgRawDataRecorder.h \\\n    SystemService/EmgSignalProcessor.h \\\n"),
]


def patch_pro() -> None:
    path = ROOT / "AutoTestTool.pro"
    text = path.read_text(encoding="utf-8-sig")
    for old, new in PRO_SNIPPETS:
        if "T30EmgRawDataRecorder" not in text:
            if old not in text:
                raise SystemExit(f"missing pro anchor: {old!r}")
            text = text.replace(old, new, 1)
    path.write_text(text, encoding="utf-8-sig", newline="\r\n")
    print("patched AutoTestTool.pro")


def patch_header(path: Path) -> None:
    text = path.read_text(encoding="utf-8-sig")
    if "T30EmgRawDataRecorder" in text:
        print("skip header", path.name)
        return
    text = text.replace(
        '#include "SystemService/EmgSignalProcessor.h"\n',
        '#include "SystemService/EmgSignalProcessor.h"\n#include "SystemService/T30EmgRawDataRecorder.h"\n',
        1,
    )
    text = text.replace(
        "    bool m_emgSampleActive;\n",
        "    bool m_emgSampleActive;\n    T30EmgRawDataRecorder m_emgRawRecorder;\n",
        1,
    )
    path.write_text(text, encoding="utf-8-sig", newline="\r\n")
    print("patched header", path.name)


def patch_cpp(path: Path, tag: str) -> None:
    text = path.read_text(encoding="utf-8-sig")
    if "m_emgRawRecorder" in text:
        print("skip cpp", path.name)
        return

    toggle_old = """    if (m_emgSampleActive) {
        m_emgProcessor.reset();
        m_emgProcessor.setCollecting(true);
        resetEmgRmsPlot();
        m_emgRelayTimer->start();
    } else {
        m_emgProcessor.setCollecting(false);
        m_emgRelayTimer->stop();
    }"""
    toggle_new = f"""    if (m_emgSampleActive) {{
        m_emgProcessor.reset();
        m_emgProcessor.setCollecting(true);
        resetEmgRmsPlot();
        if (m_emgRawRecorder.startSession(QStringLiteral("{tag}"))) {{
            AppendLogMessage(QStringLiteral("原始数据保存: %1").arg(m_emgRawRecorder.currentFilePath()));
        }} else {{
            AppendLogMessage(QStringLiteral("原始数据文件创建失败，请检查目录权限"));
        }}
        m_emgRelayTimer->start();
    }} else {{
        m_emgProcessor.setCollecting(false);
        m_emgRelayTimer->stop();
        m_emgRawRecorder.stopSession();
    }}"""
    if toggle_old not in text:
        raise SystemExit(f"toggle block missing in {path}")
    text = text.replace(toggle_old, toggle_new, 1)

    handle_old = """    const EmgProcessResult result = m_emgProcessor.processBatch(adcPoints);
    updateEmgResultDisplay(result);

    AppendLogMessage(QStringLiteral("""
    handle_new = """    const EmgProcessResult result = m_emgProcessor.processBatch(adcPoints);
    m_emgRawRecorder.appendBatch(adcPoints);
    updateEmgResultDisplay(result);

    AppendLogMessage(QStringLiteral("""
    if handle_old not in text:
        raise SystemExit(f"handleEmg block missing in {path}")
    text = text.replace(handle_old, handle_new, 1)

    path.write_text(text, encoding="utf-8-sig", newline="\r\n")
    print("patched cpp", path.name)


def main() -> None:
    patch_pro()
    patch_header(ROOT / "t30pelvichosttest.h")
    patch_header(ROOT / "t30abdomenhosttest.h")
    patch_cpp(ROOT / "t30pelvichosttest.cpp", "Pelvic")
    patch_cpp(ROOT / "t30abdomenhosttest.cpp", "Abdomen")


if __name__ == "__main__":
    main()

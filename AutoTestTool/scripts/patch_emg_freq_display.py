#!/usr/bin/env python3
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent

OLD_DISPLAY = "ui->label_emgFreqValue->setText(QString::number(result.freqTenthHz));"
NEW_DISPLAY = "ui->label_emgFreqValue->setText(QString::number(result.freqTenthHz / 10.0, 'f', 1));"

OLD_LOG = '.arg(result.freqTenthHz));'
NEW_LOG = ".arg(result.freqTenthHz / 10.0, 0, 'f', 1));"

for fname in ("t30pelvichosttest.cpp", "t30abdomenhosttest.cpp"):
    path = ROOT / fname
    text = path.read_text(encoding="utf-8-sig")
    if OLD_DISPLAY not in text:
        raise SystemExit(f"missing display line in {fname}")
    text = text.replace(OLD_DISPLAY, NEW_DISPLAY)
    # update log line: only the one after freqTenthHz in emg handler
    if "频率=%2 (0.1Hz)" in text:
        text = text.replace("频率=%2 (0.1Hz)", "频率=%2 Hz")
    elif "freqTenthHz" in text and OLD_LOG in text:
        pass
    # replace log arg - find block near freqTenthHz
    idx = text.find("result.freqTenthHz));")
    if idx < 0:
        raise SystemExit(f"missing log arg in {fname}")
    text = text[:idx] + "result.freqTenthHz / 10.0, 0, 'f', 1));" + text[idx + len("result.freqTenthHz));"):]
    path.write_text(text, encoding="utf-8-sig", newline="\r\n")
    print("updated", fname)

for fname in ("t30pelvichosttest.ui", "t30abdomenhosttest.ui"):
    path = ROOT / fname
    text = path.read_text(encoding="utf-8")
    text = text.replace("<string>频率(0.1Hz):</string>", "<string>频率(Hz):</string>")
    path.write_text(text, encoding="utf-8", newline="\r\n")
    print("updated", fname)

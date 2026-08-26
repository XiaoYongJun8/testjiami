#!/usr/bin/env python3
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent

NEW_BODY = r'''void {cls}::handleEmgAdcPayload(const QByteArray &data)
{{
    static constexpr int kEmgPayloadSize = EmgSignalProcessor::kSampleBatchSize * 2 + 4;
    if (data.size() < kEmgPayloadSize) {{
        AppendLogMessage(QStringLiteral("\u808c\u7535ADC\u6570\u636e\u957f\u5ea6\u4e0d\u8db3[%1]\uff0c\u9700\u8981\u81f3\u5c1136\u5b57\u8282(16\u70b9+\u5305ID)").arg(data.size()));
        return;
    }}

    quint16 rawAdc[EmgSignalProcessor::kSampleBatchSize];
    int16_t adcPoints[EmgSignalProcessor::kSampleBatchSize];
    for (int i = 0; i < EmgSignalProcessor::kSampleBatchSize; ++i) {{
        const int offset = i * 2;
        rawAdc[i] = static_cast<quint16>(
            (static_cast<quint8>(data.at(offset)) << 8)
            | static_cast<quint8>(data.at(offset + 1)));
        adcPoints[i] = static_cast<int16_t>(rawAdc[i]);
    }}

    const int packetIdOffset = EmgSignalProcessor::kSampleBatchSize * 2;
    const quint32 packetId = (static_cast<quint32>(static_cast<quint8>(data.at(packetIdOffset))) << 24)
                           | (static_cast<quint32>(static_cast<quint8>(data.at(packetIdOffset + 1))) << 16)
                           | (static_cast<quint32>(static_cast<quint8>(data.at(packetIdOffset + 2))) << 8)
                           | static_cast<quint32>(static_cast<quint8>(data.at(packetIdOffset + 3)));

    m_emgRawRecorder.appendBatch(packetId, rawAdc);
    const EmgProcessResult result = m_emgProcessor.processBatch(adcPoints);
    updateEmgResultDisplay(result);

    AppendLogMessage(QStringLiteral("\u808c\u7535\u7ed3\u679c: RMS=%1 uV, \u9891\u7387=%2 Hz, \u5305ID=%3")
                         .arg(result.rmsUv)
                         .arg(result.freqTenthHz / 10.0, 0, 'f', 1)
                         .arg(packetId));
}}'''


def patch_cpp(path: Path, cls: str) -> None:
    text = path.read_text(encoding="utf-8-sig")
    pat = rf"void {cls}::handleEmgAdcPayload\(const QByteArray &data\)\s*\{{.*?\n\}}"
    m = re.search(pat, text, re.S)
    if not m:
        raise SystemExit(f"handleEmgAdcPayload not found in {path.name}")
    text = text[: m.start()] + NEW_BODY.format(cls=cls) + text[m.end() :]
    path.write_text(text, encoding="utf-8-sig", newline="\r\n")
    print("patched", path.name)


def main() -> None:
    patch_cpp(ROOT / "t30pelvichosttest.cpp", "T30PelvicHostTest")
    patch_cpp(ROOT / "t30abdomenhosttest.cpp", "T30AbdomenHostTest")


if __name__ == "__main__":
    main()

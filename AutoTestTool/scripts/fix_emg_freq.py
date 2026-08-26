#!/usr/bin/env python3
"""Fix EMG frequency calculation (EmgSignalProcessor + L30 diffproducttest)."""
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent


def write_bom(path: Path, text: str) -> None:
    path.write_text(text, encoding="utf-8-sig", newline="\r\n")


def fix_emg_processor() -> None:
    path = ROOT / "SystemService/EmgSignalProcessor.cpp"
    text = path.read_text(encoding="utf-8-sig")

    old_init = """    EmgFilter::lowFilterInit(EmgFilter::EMG_RMS_CH, m_config.sampleFreq, 800.0f);
    EmgFilter::highFilterInit(EmgFilter::EMG_RMS_CH, m_config.sampleFreq, 5.0f);
    EmgFilter::lowFilterInit(EmgFilter::EMG_FREQ_CH, m_config.sampleFreq, 80.0f);
}"""
    new_init = """    EmgFilter::lowFilterInit(EmgFilter::EMG_RMS_CH, m_config.sampleFreq, 800.0f);
    EmgFilter::highFilterInit(EmgFilter::EMG_RMS_CH, m_config.sampleFreq, 5.0f);
    EmgFilter::lowFilterInit(EmgFilter::EMG_FREQ_CH, m_config.sampleFreq, 80.0f);
    EmgFilter::highFilterInit(EmgFilter::EMG_FREQ_CH, m_config.sampleFreq, 5.0f);
}"""
    if old_init not in text:
        raise RuntimeError("EmgSignalProcessor init block not found")
    text = text.replace(old_init, new_init)

    old_loop = """        m_lpfPelvicBuf[kChannel1][index] = EmgFilter::lowFilterCal(
            EmgFilter::EMG_RMS_CH, m_pelvicBuf[kChannel1][index]);
        m_lpfFreqBuf[kChannel1][index] = EmgFilter::lowFilterCal(
            EmgFilter::EMG_FREQ_CH, m_pelvicBuf[kChannel1][index]);

        for (uint8_t chan = 0; chan < 1; ++chan) {
            if (m_relayCnt >= static_cast<uint16_t>(m_config.relayTimeMs)) {
                if (m_lpfSampleCnt[chan] < kWindowSize) {
                    ++m_lpfSampleCnt[chan];

                    if ((m_lpfFreqBuf[chan][index] > 0.0001f) && (m_lpfSampleBuf[chan] < -0.0001f)) {
                        m_lpfUpFlag[chan] = 1;
                        if (m_lpfFirstFlag[chan] == 0) {
                            m_lpfTotalCnt[chan] = 0;
                            m_lpfStartCnt[chan] = m_lpfSampleCnt[chan];
                        }
                    } else if ((m_lpfFreqBuf[chan][index] < -0.0001f) && (m_lpfSampleBuf[chan] > 0.0001f)) {
                        if (m_lpfUpFlag[chan] == 1) {
                            m_lpfUpFlag[chan] = 0;
                            m_lpfFinishCnt[chan] = m_lpfSampleCnt[chan];
                            ++m_lpfTotalCnt[chan];
                            m_lpfFirstFlag[chan] = 1;
                        }
                    }

                    m_lpfSampleBuf[chan] = m_lpfFreqBuf[chan][index];"""
    new_loop = """        m_lpfPelvicBuf[kChannel1][index] = EmgFilter::lowFilterCal(
            EmgFilter::EMG_RMS_CH, m_pelvicBuf[kChannel1][index]);
        m_lpfFreqBuf[kChannel1][index] = EmgFilter::lowFilterCal(
            EmgFilter::EMG_FREQ_CH, m_pelvicBuf[kChannel1][index]);
        const float hfMain = EmgFilter::highFilterCal(
            EmgFilter::EMG_RMS_CH, m_lpfPelvicBuf[kChannel1][index]);
        const float hfForFreq = EmgFilter::highFilterCal(
            EmgFilter::EMG_FREQ_CH, m_lpfFreqBuf[kChannel1][index]);

        for (uint8_t chan = 0; chan < 1; ++chan) {
            if (m_relayCnt >= static_cast<uint16_t>(m_config.relayTimeMs)) {
                if (m_lpfSampleCnt[chan] < kWindowSize) {
                    ++m_lpfSampleCnt[chan];

                    if ((hfForFreq > 0.0001f) && (m_lpfSampleBuf[chan] < -0.0001f)) {
                        m_lpfUpFlag[chan] = 1;
                        if (m_lpfFirstFlag[chan] == 0) {
                            m_lpfTotalCnt[chan] = 0;
                            m_lpfStartCnt[chan] = m_lpfSampleCnt[chan];
                        }
                    } else if ((hfForFreq < -0.0001f) && (m_lpfSampleBuf[chan] > 0.0001f)) {
                        if (m_lpfUpFlag[chan] == 1) {
                            m_lpfUpFlag[chan] = 0;
                            m_lpfFinishCnt[chan] = m_lpfSampleCnt[chan];
                            ++m_lpfTotalCnt[chan];
                            m_lpfFirstFlag[chan] = 1;
                        }
                    }

                    m_lpfSampleBuf[chan] = hfForFreq;"""
    if old_loop not in text:
        raise RuntimeError("EmgSignalProcessor LPF loop block not found")
    text = text.replace(old_loop, new_loop)

    old_main = """                    if ((m_pelvicBuf[chan][index] > 0.0001f) && (m_sampleBuf[chan] < -0.0001f)) {
                        m_upFlag[chan] = 1;
                        if (m_firstFlag[chan] == 0) {
                            m_totalCnt[chan] = 0;
                            m_startCnt[chan] = m_sampleCnt[chan];
                        }
                    } else if ((m_pelvicBuf[chan][index] < -0.0001f) && (m_sampleBuf[chan] > 0.0001f)) {
                        if (m_upFlag[chan] == 1) {
                            m_upFlag[chan] = 0;
                            m_finishCnt[chan] = m_sampleCnt[chan];
                            ++m_totalCnt[chan];
                            m_firstFlag[chan] = 1;
                        }
                    }

                    m_sampleBuf[chan] = m_pelvicBuf[chan][index];"""
    new_main = """                    if ((hfMain > 0.0001f) && (m_sampleBuf[chan] < -0.0001f)) {
                        m_upFlag[chan] = 1;
                        if (m_firstFlag[chan] == 0) {
                            m_totalCnt[chan] = 0;
                            m_startCnt[chan] = m_sampleCnt[chan];
                        }
                    } else if ((hfMain < -0.0001f) && (m_sampleBuf[chan] > 0.0001f)) {
                        if (m_upFlag[chan] == 1) {
                            m_upFlag[chan] = 0;
                            m_finishCnt[chan] = m_sampleCnt[chan];
                            ++m_totalCnt[chan];
                            m_firstFlag[chan] = 1;
                        }
                    }

                    m_sampleBuf[chan] = hfMain;"""
    if old_main not in text:
        raise RuntimeError("EmgSignalProcessor main loop block not found")
    text = text.replace(old_main, new_main)

    text = text.replace(
        "                    if (m_freqRms[kChannel1] < 800) {",
        "                    if (m_freqRms[kChannel1] < 2000) {",
    )

    write_bom(path, text)
    print("Patched EmgSignalProcessor.cpp")


def fix_diffproducttest_h() -> None:
    path = ROOT / "diffproducttest.h"
    text = path.read_text(encoding="utf-8-sig")

    if "EmgSignalProcessor.h" not in text:
        text = text.replace(
            '#include "SystemService/ScannerBarcodeManager.h"\n',
            '#include "SystemService/ScannerBarcodeManager.h"\n'
            '#include "SystemService/EmgSignalProcessor.h"\n',
        )

    if "m_emgRelayTimer" not in text:
        text = text.replace(
            "    void slot_analysisBleSlaveData(QByteArray data);\n",
            "    void slot_analysisBleSlaveData(QByteArray data);\n"
            "    void SlotEmgRelayTick();\n",
        )
        text = text.replace(
            "    void HandleL3CmdData(QByteArray bufferByteArray);\n",
            "    void HandleL3CmdData(QByteArray bufferByteArray);\n"
            "    void initEmgProcessors();\n"
            "    double parseEmgRmsPacket(const QByteArray &data, EmgSignalProcessor &processor, double &rmsVal);\n",
        )
        text = text.replace(
            "    QTimer  *m_heartpTimer;\n",
            "    QTimer  *m_heartpTimer;\n"
            "    QTimer  *m_emgRelayTimer;\n"
            "    EmgSignalProcessor m_emgProcessorCh1;\n"
            "    EmgSignalProcessor m_emgProcessorCh2;\n",
        )

    write_bom(path, text)
    print("Patched diffproducttest.h")


def fix_diffproducttest_cpp() -> None:
    path = ROOT / "diffproducttest.cpp"
    text = path.read_text(encoding="utf-8-sig")

    if "initEmgProcessors" not in text:
        # constructor init - find after m_heartpTimer setup
        marker = "    m_heartpTimer = new QTimer(0);\n"
        if marker not in text:
            raise RuntimeError("heart timer init not found")
        text = text.replace(
            marker,
            marker
            + "    m_emgRelayTimer = new QTimer(this);\n"
            + "    m_emgRelayTimer->setInterval(1);\n"
            + "    connect(m_emgRelayTimer, SIGNAL(timeout()), this, SLOT(SlotEmgRelayTick()));\n"
            + "    initEmgProcessors();\n",
        )

    if "void diffProductTest::initEmgProcessors" not in text:
        insert_before = "void diffProductTest:: slot_analysisBleSlaveData(QByteArray data)"
        helper = """
void diffProductTest::initEmgProcessors()
{
    EmgSignalProcessor::Config cfg;
    cfg.sampleFreq = 2048.0f;
    cfg.relayTimeMs = 800;
    cfg.vRef = 4095;
    cfg.hardGain = 315;
    cfg.subtractVRefFromRaw = false;
    cfg.applyNotchFilter = false;
    m_emgProcessorCh1.setConfig(cfg);
    m_emgProcessorCh2.setConfig(cfg);
}

void diffProductTest::SlotEmgRelayTick()
{
    m_emgProcessorCh1.tick1Ms();
    m_emgProcessorCh2.tick1Ms();
}

double diffProductTest::parseEmgRmsPacket(const QByteArray &data, EmgSignalProcessor &processor, double &rmsVal)
{
    if (data.size() < 8) {
        return 0.0;
    }

    auto readBe16 = [&data](int offset) -> quint16 {
        return static_cast<quint16>((static_cast<quint8>(data.at(offset)) << 8)
                                    | static_cast<quint8>(data.at(offset + 1)));
    };

    const quint16 rms0 = readBe16(0);
    const quint16 rms1 = readBe16(2);
    const quint16 rms2 = readBe16(4);
    const quint16 rms3 = readBe16(6);
    rmsVal = (rms0 + rms1 + rms2 + rms3) / 4.0;

    quint16 deviceFreqTenthHz = 0;
    if (data.size() >= 10) {
        deviceFreqTenthHz = readBe16(8);
    }

    int16_t adcPoints[EmgSignalProcessor::kSampleBatchSize];
    const quint16 rmsSeries[4] = { rms0, rms1, rms2, rms3 };
    for (int i = 0; i < EmgSignalProcessor::kSampleBatchSize; ++i) {
        const quint16 sample = rmsSeries[i / 4];
        adcPoints[i] = static_cast<int16_t>(sample > 32767 ? 32767 : sample);
    }

    const EmgProcessResult hostResult = processor.processBatch(adcPoints);
    if (deviceFreqTenthHz > 0) {
        return deviceFreqTenthHz / 10.0;
    }
    if (hostResult.freqTenthHz > 0) {
        return hostResult.freqTenthHz / 10.0;
    }
    return 0.0;
}

"""
        if insert_before not in text:
            raise RuntimeError("slot_analysisBleSlaveData anchor not found")
        text = text.replace(insert_before, helper + insert_before)

    # Replace ch1 EMG parsing block
    old_ch1 = """            ch1gatherrms.clear();
            ch1gatherrms.append(static_cast<quint8>(data.at(0)));
            ch1gatherrms.append(static_cast<quint8>(data.at(1)));
            ch1gatherrms.append(static_cast<quint8>(data.at(2)));
            ch1gatherrms.append(static_cast<quint8>(data.at(3)));
            ch1gatherrms.append(static_cast<quint8>(data.at(4)));
            ch1gatherrms.append(static_cast<quint8>(data.at(5)));
            ch1gatherrms.append(static_cast<quint8>(data.at(6)));
            ch1gatherrms.append(static_cast<quint8>(data.at(7)));
            ch1gatherrms.append(static_cast<quint8>(data.at(8)));
            ch1gatherrms.append(static_cast<quint8>(data.at(9)));

            quint16 val0 = static_cast<quint16>(ch1gatherrms.at(0))<<8;
            quint8  val1 = static_cast<quint8>(ch1gatherrms.at(1));

            quint16 val2 = static_cast<quint16>(ch1gatherrms.at(2))<<8;
            quint8  val3 = static_cast<quint8>(ch1gatherrms.at(3));

            quint16 val4 = static_cast<quint16>(ch1gatherrms.at(4))<<8;
            quint8  val5 = static_cast<quint8>(ch1gatherrms.at(5));

            quint16 val6 = static_cast<quint16>(ch1gatherrms.at(6))<<8;
            quint8  val7 = static_cast<quint8>(ch1gatherrms.at(7));

            quint16 val8 = static_cast<quint16>(ch1gatherrms.at(8))<<8;
            quint8  val9 = static_cast<quint8>(ch1gatherrms.at(9));

            ch1gatherrmsval = (val0|val1)+ (val2|val3)+ (val4|val5)+ (val6|val7);
            ch1gatherrmsfreq  = (val8|val9)/10.0;
            ch1gatherrmsval/=4.0;"""
    new_ch1 = """            if (!m_emgRelayTimer->isActive()) {
                m_emgProcessorCh1.reset();
                m_emgProcessorCh2.reset();
                m_emgProcessorCh1.setCollecting(true);
                m_emgProcessorCh2.setCollecting(true);
                m_emgRelayTimer->start();
            }
            ch1gatherrmsfreq = parseEmgRmsPacket(data, m_emgProcessorCh1, ch1gatherrmsval);"""
    if old_ch1 not in text:
        raise RuntimeError("ch1 EMG block not found")
    text = text.replace(old_ch1, new_ch1)

    old_ch2 = """            ch2gatherrms.clear();
            ch2gatherrms.append(static_cast<quint8>(data.at(0)));
            ch2gatherrms.append(static_cast<quint8>(data.at(1)));
            ch2gatherrms.append(static_cast<quint8>(data.at(2)));
            ch2gatherrms.append(static_cast<quint8>(data.at(3)));
            ch2gatherrms.append(static_cast<quint8>(data.at(4)));
            ch2gatherrms.append(static_cast<quint8>(data.at(5)));
            ch2gatherrms.append(static_cast<quint8>(data.at(6)));
            ch2gatherrms.append(static_cast<quint8>(data.at(7)));
            ch2gatherrms.append(static_cast<quint8>(data.at(8)));
            ch2gatherrms.append(static_cast<quint8>(data.at(9)));

            quint16 val0 = static_cast<quint16>(ch2gatherrms.at(0))<<8;
            quint8  val1 = static_cast<quint8>(ch2gatherrms.at(1));

            quint16 val2 = static_cast<quint16>(ch2gatherrms.at(2))<<8;
            quint8  val3 = static_cast<quint8>(ch2gatherrms.at(3));

            quint16 val4 = static_cast<quint16>(ch2gatherrms.at(4))<<8;
            quint8  val5 = static_cast<quint8>(ch2gatherrms.at(5));

            quint16 val6 = static_cast<quint16>(ch2gatherrms.at(6))<<8;
            quint8  val7 = static_cast<quint8>(ch2gatherrms.at(7));

            quint16 val8 = static_cast<quint16>(ch2gatherrms.at(8))<<8;
            quint8  val9 = static_cast<quint8>(ch2gatherrms.at(9));

            ch2gatherrmsval = (val0|val1)+ (val2|val3)+ (val4|val5)+ (val6|val7);
            ch2gatherrmsfreq  = (val8|val9)/10.0;
            ch2gatherrmsval/=4.0;"""
    new_ch2 = """            if (!m_emgRelayTimer->isActive()) {
                m_emgProcessorCh1.reset();
                m_emgProcessorCh2.reset();
                m_emgProcessorCh1.setCollecting(true);
                m_emgProcessorCh2.setCollecting(true);
                m_emgRelayTimer->start();
            }
            ch2gatherrmsfreq = parseEmgRmsPacket(data, m_emgProcessorCh2, ch2gatherrmsval);"""
    if old_ch2 not in text:
        raise RuntimeError("ch2 EMG block not found")
    text = text.replace(old_ch2, new_ch2)

    # Remove unused m_emgCollectActive from SlotEmgRelayTick - always tick both processors when timer runs

    write_bom(path, text)
    print("Patched diffproducttest.cpp")


def fix_t30_relay() -> None:
    for name in ["t30pelvichosttest.cpp", "t30abdomenhosttest.cpp"]:
        path = ROOT / name
        if not path.exists():
            continue
        text = path.read_text(encoding="utf-8-sig")
        if "relayTimeMs = 800" in text:
            continue
        text = text.replace("emgCfg.relayTimeMs = 400;", "emgCfg.relayTimeMs = 800;")
        text = text.replace("emgCfg.hardGain = 1125;", "emgCfg.hardGain = 315;")
        write_bom(path, text)
        print(f"Patched {name} EMG config")


def main() -> None:
    fix_emg_processor()
    fix_diffproducttest_h()
    fix_diffproducttest_cpp()
    fix_t30_relay()
    print("Done.")


if __name__ == "__main__":
    main()

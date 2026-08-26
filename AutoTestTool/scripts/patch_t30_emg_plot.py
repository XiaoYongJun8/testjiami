#!/usr/bin/env python3
"""Add EMG RMS waveform plot to T30 pelvic/abdomen host pages."""
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent

UI_PLOT_WIDGET = """
                <item row="4" column="0" colspan="2">
                 <widget class="QCustomPlot" name="emg_rms_plot" native="true">
                  <property name="minimumSize">
                   <size>
                    <width>0</width>
                    <height>220</height>
                   </size>
                  </property>
                 </widget>
                </item>"""

UI_CUSTOMWIDGET = """
  <customwidget>
   <class>QCustomPlot</class>
   <extends>QWidget</extends>
   <header location="global">SystemService/qcustomplot.h</header>
   <container>1</container>
  </customwidget>"""

HEADER_ADDITIONS = """
    static constexpr int kEmgRmsAverageCount = 4;
    static constexpr double kEmgBatchIntervalSec = 0.008;
    static constexpr double kEmgPlotWindowSec = 10.0;

    void initEmgRmsPlot();
    void resetEmgRmsPlot();
    void appendEmgRmsSample(uint16_t rmsUv);

    QVector<double> m_emgRmsBuffer;
    double m_emgLogicalTimeSec = 0.0;
    double m_emgPlotWindowStart = 0.0;
"""

HEADER_INSERT_BEFORE = "    Ui::T30PelvicHostTest *ui;"

HEADER_INSERT_BEFORE_ABDOMEN = "    Ui::T30AbdomenHostTest *ui;"

CPP_INCLUDE = '#include "SystemService/qcustomplot.h"\n'

CPP_INIT_CALL = "    initEmgRmsPlot();\n"

CPP_METHODS = '''
void {class_name}::initEmgRmsPlot()
{{
    ui->emg_rms_plot->addGraph();
    ui->emg_rms_plot->graph(0)->setPen(QPen(QColor(40, 110, 255), 2));
    ui->emg_rms_plot->xAxis->setLabel(QStringLiteral("时间(s)"));
    ui->emg_rms_plot->yAxis->setLabel(QStringLiteral("RMS(uV)"));
    ui->emg_rms_plot->xAxis->setRange(0, kEmgPlotWindowSec);
    ui->emg_rms_plot->yAxis->setRange(0, 500);
    ui->emg_rms_plot->axisRect()->setupFullAxesBox();
    ui->emg_rms_plot->setInteractions(QCP::iRangeDrag | QCP::iRangeZoom);
    resetEmgRmsPlot();
}}

void {class_name}::resetEmgRmsPlot()
{{
    m_emgRmsBuffer.clear();
    m_emgLogicalTimeSec = 0.0;
    m_emgPlotWindowStart = 0.0;
    if (ui->emg_rms_plot->graphCount() > 0) {{
        ui->emg_rms_plot->graph(0)->data()->clear();
    }}
    ui->emg_rms_plot->xAxis->setRange(0, kEmgPlotWindowSec);
    ui->emg_rms_plot->yAxis->setRange(0, 500);
    ui->emg_rms_plot->replot(QCustomPlot::rpQueuedReplot);
}}

void {class_name}::appendEmgRmsSample(uint16_t rmsUv)
{{
    if (!m_emgSampleActive) {{
        return;
    }}

    m_emgRmsBuffer.append(static_cast<double>(rmsUv));
    m_emgLogicalTimeSec += kEmgBatchIntervalSec;

    if (m_emgRmsBuffer.size() < kEmgRmsAverageCount) {{
        return;
    }}

    double sum = 0.0;
    for (double value : m_emgRmsBuffer) {{
        sum += value;
    }}
    const double avgRms = sum / kEmgRmsAverageCount;
    m_emgRmsBuffer.clear();

    ui->emg_rms_plot->graph(0)->addData(m_emgLogicalTimeSec, avgRms);

    if (avgRms > ui->emg_rms_plot->yAxis->range().upper * 0.9) {{
        ui->emg_rms_plot->yAxis->setRange(0, avgRms * 1.2);
    }}

    if (m_emgLogicalTimeSec > m_emgPlotWindowStart + kEmgPlotWindowSec) {{
        ui->emg_rms_plot->xAxis->setRange(m_emgPlotWindowStart + kEmgPlotWindowSec,
                                          m_emgPlotWindowStart + 2.0 * kEmgPlotWindowSec);
        m_emgPlotWindowStart += kEmgPlotWindowSec;
    }}

    ui->emg_rms_plot->replot(QCustomPlot::rpQueuedReplot);
}}
'''


def patch_ui(path: Path) -> None:
    text = path.read_text(encoding="utf-8")
    if "emg_rms_plot" in text:
        print("skip ui (already patched)", path.name)
        return
    marker = '                <item row="3" column="0" colspan="2">'
    if marker not in text:
        raise SystemExit(f"ui marker missing in {path}")
    text = text.replace(marker, UI_PLOT_WIDGET + "\n" + marker, 1)
    if "<class>QCustomPlot</class>" not in text:
        text = text.replace(" </customwidgets>", UI_CUSTOMWIDGET + "\n </customwidgets>", 1)
    path.write_text(text, encoding="utf-8", newline="\r\n")
    print("patched ui", path.name)


def patch_header(path: Path, ui_member_marker: str) -> None:
    text = path.read_text(encoding="utf-8-sig")
    if "appendEmgRmsSample" in text:
        print("skip header", path.name)
        return
    if "#include <QVector>" not in text:
        text = text.replace("#include <QTimer>", "#include <QTimer>\n#include <QVector>")
    old = "    void updateEmgResultDisplay(const EmgProcessResult &result);\n"
    new = old + "    void initEmgRmsPlot();\n    void resetEmgRmsPlot();\n    void appendEmgRmsSample(uint16_t rmsUv);\n"
    if old not in text:
        raise SystemExit(f"updateEmgResultDisplay missing in {path}")
    text = text.replace(old, new, 1)
    insert = """
    static constexpr int kEmgRmsAverageCount = 4;
    static constexpr double kEmgBatchIntervalSec = 0.008;
    static constexpr double kEmgPlotWindowSec = 10.0;

    QVector<double> m_emgRmsBuffer;
    double m_emgLogicalTimeSec = 0.0;
    double m_emgPlotWindowStart = 0.0;

"""
    if ui_member_marker not in text:
        raise SystemExit(f"ui marker missing in {path}")
    text = text.replace(ui_member_marker, insert + ui_member_marker, 1)
    path.write_text(text, encoding="utf-8-sig", newline="\r\n")
    print("patched header", path.name)


def patch_cpp(path: Path, class_name: str) -> None:
    text = path.read_text(encoding="utf-8-sig")
    if "initEmgRmsPlot" in text and "appendEmgRmsSample" in text:
        print("skip cpp", path.name)
        return
    if CPP_INCLUDE.strip() not in text:
        text = text.replace(
            '#include "SystemService/multichipbluetoothprotocol.h"\n',
            '#include "SystemService/multichipbluetoothprotocol.h"\n' + CPP_INCLUDE,
            1,
        )
    anchor = "    m_emgProcessor.setConfig(emgCfg);\n"
    if anchor not in text:
        raise SystemExit(f"emg config anchor missing in {path}")
    text = text.replace(anchor, anchor + CPP_INIT_CALL, 1)

    toggle_old = """    if (m_emgSampleActive) {
        m_emgProcessor.reset();
        m_emgProcessor.setCollecting(true);
        m_emgRelayTimer->start();
    } else {
        m_emgProcessor.setCollecting(false);
        m_emgRelayTimer->stop();
    }"""
    toggle_new = """    if (m_emgSampleActive) {
        m_emgProcessor.reset();
        m_emgProcessor.setCollecting(true);
        resetEmgRmsPlot();
        m_emgRelayTimer->start();
    } else {
        m_emgProcessor.setCollecting(false);
        m_emgRelayTimer->stop();
    }"""
    if toggle_old not in text:
        raise SystemExit(f"toggle block missing in {path}")
    text = text.replace(toggle_old, toggle_new, 1)

    display_old = """void {cn}::updateEmgResultDisplay(const EmgProcessResult &result)
{{
    ui->label_emgRmsValue->setText(QString::number(result.rmsUv));
    ui->label_emgFreqValue->setText(QString::number(result.freqTenthHz / 10.0, 'f', 1));
}}""".format(cn=class_name)
    display_new = """void {cn}::updateEmgResultDisplay(const EmgProcessResult &result)
{{
    ui->label_emgRmsValue->setText(QString::number(result.rmsUv));
    ui->label_emgFreqValue->setText(QString::number(result.freqTenthHz / 10.0, 'f', 1));
    appendEmgRmsSample(result.rmsUv);
}}""".format(cn=class_name)
    if display_old not in text:
        raise SystemExit(f"updateEmgResultDisplay missing in {path}")
    text = text.replace(display_old, display_new, 1)

    insert_before = f"void {class_name}::handleEmgAdcPayload(const QByteArray &data)"
    methods = CPP_METHODS.format(class_name=class_name)
    if insert_before not in text:
        raise SystemExit(f"handleEmgAdcPayload missing in {path}")
    text = text.replace(insert_before, methods + "\n" + insert_before, 1)
    path.write_text(text, encoding="utf-8-sig", newline="\r\n")
    print("patched cpp", path.name)


def main() -> None:
    patch_ui(ROOT / "t30pelvichosttest.ui")
    patch_ui(ROOT / "t30abdomenhosttest.ui")
    patch_header(ROOT / "t30pelvichosttest.h", "    Ui::T30PelvicHostTest *ui;")
    patch_header(ROOT / "t30abdomenhosttest.h", "    Ui::T30AbdomenHostTest *ui;")
    patch_cpp(ROOT / "t30pelvichosttest.cpp", "T30PelvicHostTest")
    patch_cpp(ROOT / "t30abdomenhosttest.cpp", "T30AbdomenHostTest")


if __name__ == "__main__":
    main()

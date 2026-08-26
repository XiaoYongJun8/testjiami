#include "T30EmgRawDataRecorder.h"

#include <QDateTime>
#include <QDir>
#include <QTextStream>

T30EmgRawDataRecorder::T30EmgRawDataRecorder()
    : m_baseDir(QStringLiteral("C:/Users/MEDO/Desktop/MD_WorkSpace/T30_Project"))
{
}

void T30EmgRawDataRecorder::setBaseDir(const QString &baseDir)
{
    m_baseDir = baseDir;
}

bool T30EmgRawDataRecorder::startSession(const QString &tag)
{
    stopSession();

    const QString folderName = QDateTime::currentDateTime().toString(QStringLiteral("yyyyMMdd_HHmmss"))
                             + (tag.isEmpty() ? QString() : QStringLiteral("_") + tag);
    const QDir baseDir(m_baseDir);
    if (!baseDir.exists() && !baseDir.mkpath(QStringLiteral("."))) {
        return false;
    }

    const QString sessionDirPath = baseDir.filePath(folderName);
    if (!QDir().mkpath(sessionDirPath)) {
        return false;
    }

    m_currentFilePath = QDir(sessionDirPath).filePath(QStringLiteral("T30_RmsAdc.txt"));
    m_file.setFileName(m_currentFilePath);
    if (!m_file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        m_currentFilePath.clear();
        return false;
    }

    QTextStream out(&m_file);
    out.setCodec("UTF-8");
    out << "# T30 raw ADC (0x11): PacketID ; HEX(16 points BE) ; DEC(0-4095), one line per packet\n";
    m_recording = true;
    return true;
}

void T30EmgRawDataRecorder::stopSession()
{
    if (m_file.isOpen()) {
        m_file.close();
    }
    m_recording = false;
}

bool T30EmgRawDataRecorder::appendBatch(quint32 packetId, const quint16 rawPoints[kBatchSize])
{
    if (!m_recording || !m_file.isOpen()) {
        return false;
    }

    QTextStream out(&m_file);
    out.setCodec("UTF-8");

    out << packetId << QStringLiteral(" ; ");

    for (int i = 0; i < kBatchSize; ++i) {
        if (i > 0) {
            out << ',';
        }
        out << QStringLiteral("0x%1").arg(rawPoints[i], 4, 16, QLatin1Char('0')).toUpper();
    }

    out << QStringLiteral(" ; ");

    for (int i = 0; i < kBatchSize; ++i) {
        if (i > 0) {
            out << ',';
        }
        out << rawPoints[i];
    }

    out << '\n';
    out.flush();
    return true;
}

bool T30EmgRawDataRecorder::isRecording() const
{
    return m_recording;
}

QString T30EmgRawDataRecorder::currentFilePath() const
{
    return m_currentFilePath;
}

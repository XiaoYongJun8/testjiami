#ifndef T30EMGRAWDATARECORDER_H
#define T30EMGRAWDATARECORDER_H

#include <QFile>
#include <QString>
#include <QtGlobal>

class T30EmgRawDataRecorder
{
public:
    static constexpr int kBatchSize = 16;

    T30EmgRawDataRecorder();

    void setBaseDir(const QString &baseDir);
    bool startSession(const QString &tag);
    void stopSession();
    bool appendBatch(quint32 packetId, const quint16 rawPoints[kBatchSize]);
    bool isRecording() const;
    QString currentFilePath() const;

private:
    QString m_baseDir;
    QString m_currentFilePath;
    QFile m_file;
    bool m_recording = false;
};

#endif // T30EMGRAWDATARECORDER_H

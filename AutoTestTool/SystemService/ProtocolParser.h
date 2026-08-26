#ifndef PROTOCOLPARSER_H
#define PROTOCOLPARSER_H


#include <QThread>
#include <QMutex>
#include <QQueue>

class ProtocolParser : public QThread
{
    Q_OBJECT
public:
    explicit ProtocolParser(QObject *parent = nullptr);
    ~ProtocolParser();

    static ProtocolParser*  GetInstance();

    // 线程控制
    void startParser();
    void stopParser();

    // 发送数据（线程安全）
    void sendPacket(quint8 srcAddr, quint8 destAddr, quint8 cmd, const QByteArray &data);

    QByteArray& PacketParserData(quint8 srcAddr, quint8 destAddr, quint8 cmd, const QByteArray &data);

public slots:
           void SlotRecvBytearr(const QByteArray& data);

signals:
    void packetReceived(quint8 srcAddr, quint8 destAddr, quint8 cmd, const QByteArray &data);
    void errorOccurred(const QString &error);
    void portOpened(bool success);
    void SignallogLineEditMessage(QString msg);
protected:
    void run() override;

private:
    enum ParseState {
        STATE_HEADER1,
        STATE_HEADER2,
        STATE_LENGTH,
        STATE_SRC_ADDR,
        STATE_DEST_ADDR,
        STATE_CMD,
        STATE_DATA,
        STATE_CRC
    };

    QMutex m_mutex;
    bool m_running;
    ParseState m_state;
    QByteArray m_buffer;
    quint8 m_expectedLength;
    quint8 m_bytesRemaining;
    QByteArray m_sendByteArray;
    QByteArray m_RecvByteArray;
    QByteArray packet;
    quint16 calculateCrc(const QByteArray &data);
    void processPacket();
    bool writeToPort(const QByteArray &data);
};



#endif // PROTOCOLPARSER_H

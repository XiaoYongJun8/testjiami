#ifndef HEXFILEPARSER_H
#define HEXFILEPARSER_H


#include <QObject>
#include <QFile>
#include <QVector>
#include <QMap>

typedef struct {
    quint32 address;
    QByteArray data;
} HexRecord;

class HexFileParser : public QObject
{
    Q_OBJECT
public:
     HexFileParser(QObject *parent = nullptr);
    bool verifyChecksum(const QByteArray &data, quint8 checksum);
     QMap<quint32, QByteArray> getMemoryMap() const;
     quint32 getStartAddress() const;
     quint32 getEndAddress() const;
     quint32 getProgramSize() const;
     quint32 getCheckSum() const;

     bool parseLine(const QString &line);

     void  parainit();

     bool parseFile(const QString &filePath);

     QByteArray&  getmemoryMapData(int block);
     QByteArray getmemoryMapDataCopy(int block);

     static HexFileParser* GetInstance();

     quint32 calculateChecksum(const QMap<quint32, QByteArray>& memoryMap,quint32 startAddr,quint32 endAddr);
private:
    QMap<quint32, QByteArray> memoryMap;
    quint32 startAddress;
    quint32 startdataoffsetAddress;
    quint32 startOffsetAddress;
    quint32 endAddress;
    quint32 fillstartAddress;
    quint32 filloffsetAddress;
    quint32 programSize;
    quint32 checksumtotalfile;
    int init_once = 0;

signals:
    void parserhexfinsh();
    void SignallogLineEditMessage(QString msg);
};



#endif // HEXFILEPARSER_H

#ifndef OTAPROCESS_H
#define OTAPROCESS_H



#include <QThread>
#include <QMutex>
#include <QVector>
#include <QMap>
#include "SystemService/CustomBlueTooth.h "

class otaprocess : public QThread
{
    Q_OBJECT
public:
    explicit otaprocess(QObject *parent = nullptr);
    ~otaprocess();
    void startotaprocess();
    void stopotaprocess();
    static otaprocess*  GetInstance();
    quint32   calculateChecksum(const QMap<quint32, QByteArray>& memoryMap,quint32 startAddr,quint32 endAddr);
    void send_test_cmd();
    quint32  Decode_Key_Calculate(quint32 u32Decode_Seed);

    void selecttaraddr(quint8 taraddr);
    void parainit();
    void send_otahandleshake_cmd();
    void send_apptoboot_cmd();
    void send_getseek_cmd();
    void  send_keys_cmd();
    void  send_startaddr_cmd();
    void  send_totalsize_cmd();
    void  send_earseflash_cmd();
    void  send_blockdata_cmd();
    void  send_checksum_cmd();
    void  send_boottoapp_cmd();

    void  set_process_step(int step);

    void set_handshake_resault(int res);

    void set_apptoboot_resault(int res);

    void set_seed_res(int res);

    void  set_keys_res(int res);

    void set_startaddr_res(int res);
    void  set_totalbyte_res(int res);
    void set_earseflash_res(int res);
    void set_writeblock_res(int block,int datares);
    void set_checksum_res(int res);
    void  set_boottoapp_res(int res);


    void  otahandshakewait();
    void  otaapptobootwait();
    void  otagetseekwait();
    void  otagetkeywait();
    void  otagetstartaddrwait();
    void  otagettotalsizewait();
    void  otagetearseflashwait();
    void  otagetblockdatawait();
    void  otagetchecksumwait();
    void  otagetboottoappwait();

    quint8 target_addr;

    quint32 otarpocessstep;
    quint32 waithandshakeresault;
    quint32 waitapptobootres;
    quint32 waitseedres;
    quint32 calkeys;
    quint32 getkeysres;
    quint32 startaddr;
    quint32 startaddrres;
    quint32 totalbytes;
    quint32 totalbytesres;
    quint32 earseflashres;
    quint32 blockcnt;
    quint32 lastblockcnt;
    quint32 blockres;
    quint32 blockdatares;
    quint32 calchecksum;
    quint32 hexchecksum;
    quint32 checksumres;
    quint32 boottoappres;

    quint32 sendcnt;
    quint32 timeoutcount;


public slots:
   

signals:
    void SignallogLineEditMessage(QString msg);
    void SendOtaData(QByteArray);

protected:
    void run() override;

private:
    enum processState {
        OTA_HAND_SHAKE = 0,
        OTA_HAND_SHAKE_WAIT,
        OTA_APP_TO_BOOT,
        OTA_APP_TO_BOOT_WAIT,
        OTA_GET_SEEK,
        OTA_GET_SEEK_WAIT,
        OTA_SEND_KEYS,
        OTA_SEND_KEYS_WAIT,
        OTA_SEND_START_ADDR,
        OTA_SEND_START_ADDR_WAIT,
        OTA_SEND_TOTAL_SIZE,
        OTA_SEND_TOTAL_SIZE_WAIT,
        OTA_SEND_EARSE_FLASH,  
        OTA_SEND_EARSE_FLASH_WAIT,
        OTA_SEND_BLOCK_DATA,
        OTA_SEND_BLOCK_DATA_WAIT,
        OTA_SEND_CHECKSUM,
        OTA_SEND_CHECKSUM_WAIT,
        OTA_SEND_BOOT_TOAPP,
        OTA_SEND_BOOT_TOAPP_WAIT,
        OTA_SEND_TEST_CMD,
    };

    QByteArray cmddata;
    QMap<quint32, QByteArray> memoryMap;
    QByteArray hexvailddata;

    QByteArray ploydata;
    QByteArray cmdsenddata;

    CustomBlueTooth* pCustomBlueTooth;

};



#endif // OTAPROCESS_H

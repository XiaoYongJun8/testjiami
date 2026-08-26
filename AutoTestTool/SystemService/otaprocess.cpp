#include "SystemService/logutil.h" 
#include <QThread>
#include "SystemService/otaprocess.h "
#include "SystemService/ProtocolParser.h"
#include "SystemService/hexfileparser.h"

#include "mainwindow.h"
#include "diffproducttest.h"

#include "global.h"

#define  default_value  0xFF

//#define  target_addr 0x02

//#define thread_time   100

//#define over_time  (5000)

#define thread_time   10

#define over_time  (1000)

#define  resend_times (100)

uint32_t Decode_Key_Calculate(uint32_t u32Decode_Seed);

otaprocess::otaprocess(QObject *parent)
    : QThread(parent)
   
{
    otarpocessstep = default_value;
    waithandshakeresault = default_value;
    waitapptobootres = default_value;
    waitseedres = default_value;
    calkeys = default_value;
    getkeysres = default_value;
    startaddr = default_value;
    startaddrres =default_value;
    totalbytes = default_value;
    totalbytesres = default_value;
    earseflashres = default_value;
    blockcnt = 1;
    lastblockcnt = 0;
    blockres = 1;
    blockdatares = default_value;
    calchecksum = 0;
    checksumres = default_value;
    boottoappres = default_value;
    sendcnt = 0;
    timeoutcount = 0;
    //target_addr = 0x02;
    memoryMap.clear();

    CustomBlueTooth* pCustomBlueTooth = CustomBlueTooth::GetInstance();
}



otaprocess::~otaprocess()
{

}


void otaprocess::startotaprocess()
{

     start();
    
}

void otaprocess::parainit()
{
    otarpocessstep = default_value;
    waithandshakeresault = default_value;
    waitapptobootres = default_value;
    waitseedres = default_value;
    calkeys = default_value;
    getkeysres = default_value;
    startaddr = default_value;
    startaddrres =default_value;
    totalbytes = default_value;
    totalbytesres = default_value;
    earseflashres = default_value;
    blockcnt = 1;
    lastblockcnt = 0;
    blockres = 1;
    blockdatares = default_value;
    calchecksum = 0;
    checksumres = default_value;
    boottoappres = default_value;
    sendcnt = 0;
    timeoutcount = 0;
   // target_addr = 0x02;

    memoryMap.clear();


}

otaprocess*  otaprocess::GetInstance()
{
    static otaprocess* ins = nullptr;
    if(ins == nullptr){
        ins = new otaprocess;
    }
    return ins;
}

void otaprocess::stopotaprocess()
{
 
    if(!wait(1000)) {
        terminate();
        wait();
    }
}

void otaprocess::selecttaraddr(quint8 taraddr)
{
    target_addr = taraddr;

}

quint32 otaprocess::  calculateChecksum(const QMap<quint32, QByteArray>& memoryMap,quint32 startAddr,quint32 endAddr)
{
    quint32 checksum = 0;
    quint32 startAddr1 ;
    quint32 blockSize1;
    quint32 endAddr1;
    // 遍历map中的所有QByteArray
    for ( auto it = memoryMap.constBegin(); it != memoryMap.constEnd(); ++it)
    {
        quint32 addr = it.key();
        if (addr >= startAddr && addr <= endAddr) {
            const QByteArray& data = it.value();
            // 遍历QByteArray中的每个字节

            for (int i = 0; i < data.size(); ++i) {
                checksum += static_cast<quint8>(data.at(i));
            }
       


        }
            
    }

 
    return checksum;
}


void otaprocess:: send_test_cmd()
{

    /*构造指令数据 */
    cmddata.clear();
#if 1
    LogInfo(
        QStringLiteral("第[%1]次发送测试指令")
            .arg(sendcnt+1, 0, 10)
            .toUtf8()
            .constData()
        );
#endif
//     emit  SignallogLineEditMessage(   QStringLiteral("第[%1]次发送测试指令")
//    .arg(sendcnt+1, 0, 10)
//    .toUtf8()
//    .constData());
    /*将指令数据按照协议打包*/
    cmddata = ProtocolParser::GetInstance()->PacketParserData(0,0x01,0x00,cmddata);
    /*发送指令数据*/

    //if(pCustomBlueTooth != nullptr)
    //pCustomBlueTooth->WriteCharacteristic(diffProductTest::GetInstance()->getwriteCharacteristic(),cmddata);
}

void otaprocess:: send_otahandleshake_cmd()
{
    #if  0
    LogInfo(
        QStringLiteral("第[%1]次发送握手指令")
            .arg(sendcnt+1, 0, 10)
            .toUtf8()
            .constData()
        );
    #endif 
        emit  SignallogLineEditMessage(
            QStringLiteral("第[%1]次发送握手指令")
                .arg(sendcnt+1, 0, 10)
                .toUtf8()
                .constData()
            );
    /*构造指令数据 */
    cmddata.clear();
    cmddata.append(0x08);
    cmddata.append(0x05);
    cmddata.append(0x02);
    cmddata.append(0x30);
    /*将指令数据按照协议打包*/


    if(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_P3){
    cmddata = ProtocolParser::GetInstance()->PacketParserData(0,target_addr,0xF0,cmddata);
    } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_E1){

          cmddata.clear();
          ploydata.clear();
          ploydata.append(0x08);
          ploydata.append(0x05);
          ploydata.append(0x05);
          ploydata.append(0x58);
         MDProductE1::packageData(cmddata,MDProductE1::APP_UART_OTA_HANDSHAKE_CMD,ploydata);

    } else if((SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_ChargingCase || SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_T30PelvicHost || SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_T30AbdomenHost)){

          cmddata.clear();
          ploydata.clear();
          ploydata.append(0x08);
          ploydata.append(0x05);
          ploydata.append(0x05);
          ploydata.append(0x58);
         MDProductT30::packageData(cmddata,MDProductT30::APP_UART_OTA_HANDSHAKE_CMD,ploydata);

    }else if((SYSCOMMONINTERFACE::xPlatFormProductType >= SYSCOMMONINTERFACE::PlatFormProductType_T2)&&(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_HE2)){

    }


    emit SendOtaData(cmddata);
    /*发送指令数据*/
    //pCustomBlueTooth->WriteCharacteristic(diffProductTest::GetInstance()->getwriteCharacteristic(),cmddata);
}

void otaprocess:: send_apptoboot_cmd()
{
    #if 0
    LogInfo(
        QStringLiteral("第[%1]次发送跳转到APP指令")
            .arg(sendcnt+1, 0, 10)
            .toUtf8()
            .constData()
        );
    #endif 

    emit  SignallogLineEditMessage(QStringLiteral("第[%1]次发送跳转到APP指令")
    .arg(sendcnt+1, 0, 10)
    .toUtf8()
    .constData()); 
    
    /*构造指令数据 */
    cmddata.clear();
    /*将指令数据按照协议打包*/


    if(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_P3){
        cmddata = ProtocolParser::GetInstance()->PacketParserData(0,target_addr,0xF1,cmddata);
    } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_E1){

        cmddata.clear();
        ploydata.clear();
        MDProductE1::packageData(cmddata,MDProductE1::APP_UART_OTA_APPTOBOOT_CMD,ploydata);

    } else if((SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_ChargingCase || SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_T30PelvicHost || SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_T30AbdomenHost)){

        cmddata.clear();
        ploydata.clear();
        MDProductT30::packageData(cmddata,MDProductT30::APP_UART_OTA_APPTOBOOT_CMD,ploydata);

    }else if((SYSCOMMONINTERFACE::xPlatFormProductType >= SYSCOMMONINTERFACE::PlatFormProductType_T2)&&(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_HE2)){

    }
    /*发送指令数据*/
    emit SendOtaData(cmddata);
    //pCustomBlueTooth->WriteCharacteristic(diffProductTest::GetInstance()->getwriteCharacteristic(),cmddata);
}

void otaprocess:: send_getseek_cmd()
{
    #if 0
    LogInfo(
        QStringLiteral("第[%1]次发送获取种子命令")
            .arg(sendcnt+1, 0, 10)
            .toUtf8()
            .constData()
        );
    #endif 

    emit  SignallogLineEditMessage(
        QStringLiteral("第[%1]次发送获取种子命令")
            .arg(sendcnt+1, 0, 10)
            .toUtf8()
            .constData()
        );

    /*构造指令数据 */
    cmddata.clear();
    /*将指令数据按照协议打包*/

    if(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_P3){
    cmddata = ProtocolParser::GetInstance()->PacketParserData(0,target_addr,0xF2,cmddata);
    } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_E1){

        cmddata.clear();
        ploydata.clear();
        MDProductE1::packageData(cmddata,MDProductE1::APP_UART_OTA_GET_SEED_CMD,ploydata);

    } else if((SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_ChargingCase || SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_T30PelvicHost || SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_T30AbdomenHost)){

        cmddata.clear();
        ploydata.clear();
        MDProductT30::packageData(cmddata,MDProductT30::APP_UART_OTA_GET_SEED_CMD,ploydata);

    }else if((SYSCOMMONINTERFACE::xPlatFormProductType >= SYSCOMMONINTERFACE::PlatFormProductType_T2)&&(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_HE2)){

    }
    /*发送指令数据*/
    emit SendOtaData(cmddata);
    //pCustomBlueTooth->WriteCharacteristic(diffProductTest::GetInstance()->getwriteCharacteristic(),cmddata);
}

void otaprocess:: send_keys_cmd()
{

    /*构造指令数据 */
    cmddata.clear();
    /*根据下发的种子计算密钥 */
    calkeys = Decode_Key_Calculate(waitseedres);
    #if 0
    LogInfo(
        QStringLiteral("第[%1]次发送通过种子[%2]得到的密钥是[%3]指令")
            .arg(sendcnt+1, 0, 10)
            .arg(waitseedres, 0, 10)
            .arg(calkeys, 0, 10)
            .toUtf8()
            .constData()
        );
    #endif

    emit  SignallogLineEditMessage(
        QStringLiteral("第[%1]次发送通过种子[%2]得到的密钥是[%3]指令")
            .arg(sendcnt+1, 0, 10)
            .arg(waitseedres, 0, 10)
            .arg(calkeys, 0, 16)
            .toUtf8()
            .constData()
        );

    cmddata.append((calkeys>>24)&0xff);
    cmddata.append((calkeys>>16)&0xff);
    cmddata.append((calkeys>>8)&0xff);
    cmddata.append((calkeys>>0)&0xff);

    /*将指令数据按照协议打包*/

    if(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_P3){
    cmddata = ProtocolParser::GetInstance()->PacketParserData(0,target_addr,0xF3,cmddata);
    } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_E1){

        cmddata.clear();
        ploydata.clear();
        ploydata.append((calkeys>>24)&0xff);
        ploydata.append((calkeys>>16)&0xff);
        ploydata.append((calkeys>>8)&0xff);
        ploydata.append((calkeys>>0)&0xff);

        MDProductE1::packageData(cmddata,MDProductE1::APP_UART_OTA_CAL_KEY_CMD,ploydata);

    } else if((SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_ChargingCase || SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_T30PelvicHost || SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_T30AbdomenHost)){

        cmddata.clear();
        ploydata.clear();
        ploydata.append((calkeys>>24)&0xff);
        ploydata.append((calkeys>>16)&0xff);
        ploydata.append((calkeys>>8)&0xff);
        ploydata.append((calkeys>>0)&0xff);

        MDProductT30::packageData(cmddata,MDProductT30::APP_UART_OTA_CAL_KEY_CMD,ploydata);

    }else if((SYSCOMMONINTERFACE::xPlatFormProductType >= SYSCOMMONINTERFACE::PlatFormProductType_T2)&&(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_HE2)){

    }
    /*发送指令数据*/
    emit SendOtaData(cmddata);
   // pCustomBlueTooth->WriteCharacteristic(diffProductTest::GetInstance()->getwriteCharacteristic(),cmddata);
}

void otaprocess:: send_startaddr_cmd()
{

    /*构造指令数据 */
    cmddata.clear();

    startaddr = HexFileParser:: GetInstance()->getStartAddress();
    #if 0
    LogInfo(
        QStringLiteral("第[%1]次发送写入起始地址是[%2]的指令")
            .arg(sendcnt+1, 0, 10)
            .arg(startaddr, 0, 16)
            .toUtf8()
            .constData()
        );
    #endif 

    emit  SignallogLineEditMessage(
        QStringLiteral("第[%1]次发送写入起始地址是[%2]的指令")
            .arg(sendcnt+1, 0, 10)
            .arg(startaddr, 0, 16)
            .toUtf8()
            .constData()
        );

    cmddata.append((startaddr>>24)&0xff);
    cmddata.append((startaddr>>16)&0xff);
    cmddata.append((startaddr>>8)&0xff);
    cmddata.append((startaddr>>0)&0xff);

    /*将指令数据按照协议打包*/

    if(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_P3){
    cmddata = ProtocolParser::GetInstance()->PacketParserData(0,target_addr,0xF4,cmddata);
    } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_E1){

        cmddata.clear();
        ploydata.clear();
        ploydata.append((startaddr>>24)&0xff);
        ploydata.append((startaddr>>16)&0xff);
        ploydata.append((startaddr>>8)&0xff);
        ploydata.append((startaddr>>0)&0xff);

        MDProductE1::packageData(cmddata,MDProductE1::APP_UART_OTA_GET_START_ADDR_CMD,ploydata);

    } else if((SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_ChargingCase || SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_T30PelvicHost || SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_T30AbdomenHost)){

        cmddata.clear();
        ploydata.clear();
        ploydata.append((startaddr>>24)&0xff);
        ploydata.append((startaddr>>16)&0xff);
        ploydata.append((startaddr>>8)&0xff);
        ploydata.append((startaddr>>0)&0xff);

        MDProductT30::packageData(cmddata,MDProductT30::APP_UART_OTA_GET_START_ADDR_CMD,ploydata);

    }else if((SYSCOMMONINTERFACE::xPlatFormProductType >= SYSCOMMONINTERFACE::PlatFormProductType_T2)&&(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_HE2)){

    }
    /*发送指令数据*/
    emit SendOtaData(cmddata);
    //pCustomBlueTooth->WriteCharacteristic(diffProductTest::GetInstance()->getwriteCharacteristic(),cmddata);
}


void otaprocess:: send_totalsize_cmd()
{

    /*构造指令数据 */
    cmddata.clear();

    totalbytes = HexFileParser:: GetInstance()->getProgramSize();
    #if 0
    LogInfo(
        QStringLiteral("第[%1]次发送写入总的数据是[%2]个字节的指令")
            .arg(sendcnt+1, 0, 10)
            .arg(totalbytes, 0, 10)
            .toUtf8()
            .constData()
        );
    #endif

    emit  SignallogLineEditMessage(
        QStringLiteral("第[%1]次发送写入总的数据是[%2]个字节的指令")
            .arg(sendcnt+1, 0, 10)
            .arg(totalbytes, 0, 10)
            .toUtf8()
            .constData()
        );

    cmddata.append((totalbytes>>24)&0xff);
    cmddata.append((totalbytes>>16)&0xff);
    cmddata.append((totalbytes>>8)&0xff);
    cmddata.append((totalbytes>>0)&0xff);


    /*将指令数据按照协议打包*/

    if(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_P3){
            cmddata = ProtocolParser::GetInstance()->PacketParserData(0,target_addr,0xF5,cmddata);
    } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_E1){

        cmddata.clear();
        ploydata.clear();
        ploydata.append((totalbytes>>24)&0xff);
        ploydata.append((totalbytes>>16)&0xff);
        ploydata.append((totalbytes>>8)&0xff);
        ploydata.append((totalbytes>>0)&0xff);

        MDProductE1::packageData(cmddata,MDProductE1::APP_UART_OTA_GET_TOTAL_SIZE_CMD,ploydata);

    } else if((SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_ChargingCase || SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_T30PelvicHost || SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_T30AbdomenHost)){

        cmddata.clear();
        ploydata.clear();
        ploydata.append((totalbytes>>24)&0xff);
        ploydata.append((totalbytes>>16)&0xff);
        ploydata.append((totalbytes>>8)&0xff);
        ploydata.append((totalbytes>>0)&0xff);

        MDProductT30::packageData(cmddata,MDProductT30::APP_UART_OTA_GET_TOTAL_SIZE_CMD,ploydata);

    }else if((SYSCOMMONINTERFACE::xPlatFormProductType >= SYSCOMMONINTERFACE::PlatFormProductType_T2)&&(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_HE2)){

    }
    /*发送指令数据*/
    emit SendOtaData(cmddata);
    //pCustomBlueTooth->WriteCharacteristic(diffProductTest::GetInstance()->getwriteCharacteristic(),cmddata);
}


void otaprocess:: send_earseflash_cmd()
{

    /*构造指令数据 */
    cmddata.clear();
#if  0
    LogInfo(
        QStringLiteral("第[%1]次发送擦除flash指令")
            .arg(sendcnt+1, 0, 10)
            .toUtf8()
            .constData()
        );
#endif

emit  SignallogLineEditMessage(
    QStringLiteral("第[%1]次发送擦除flash指令")
        .arg(sendcnt+1, 0, 10)
        .toUtf8()
        .constData()
    );

    /*将指令数据按照协议打包*/

    if(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_P3){
        cmddata = ProtocolParser::GetInstance()->PacketParserData(0,target_addr,0xF6,cmddata);
    } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_E1){
        cmddata.clear();
        ploydata.clear();
        MDProductE1::packageData(cmddata,MDProductE1::APP_UART_OTA_GET_EARSE_FLASH_CMD,ploydata);

    } else if((SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_ChargingCase || SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_T30PelvicHost || SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_T30AbdomenHost)){
        cmddata.clear();
        ploydata.clear();
        MDProductT30::packageData(cmddata,MDProductT30::APP_UART_OTA_GET_EARSE_FLASH_CMD,ploydata);

    }else if((SYSCOMMONINTERFACE::xPlatFormProductType >= SYSCOMMONINTERFACE::PlatFormProductType_T2)&&(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_HE2)){

    }
    /*发送指令数据*/
    emit SendOtaData(cmddata);
    //pCustomBlueTooth->WriteCharacteristic(diffProductTest::GetInstance()->getwriteCharacteristic(),cmddata);
}


void otaprocess:: send_blockdata_cmd()
{
    QString hexstr ;
    QString hexStr;
    QByteArray E1hexvailddata;
    quint8 high;
    quint8 low ;
     QByteArray header;
     QString formattedHex;


    /*构造指令数据 */
    hexvailddata.clear();
    hexstr.clear();
    cmddata.clear();









    /*将指令数据按照协议打包*/


    if(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_P3){

            hexvailddata = HexFileParser:: GetInstance()->getmemoryMapData(blockcnt);

        /*构造*/
        if((lastblockcnt != blockcnt)&&(lastblockcnt < blockcnt)){
            lastblockcnt =  blockcnt;
            memoryMap.insert((blockcnt-1)*128, hexvailddata);
#if 0
        LogInfo(
            QStringLiteral("构造第[%1]块MEMORYMAP数据成功")
                .arg(blockcnt, 0, 10)
                .toUtf8()
                .constData()
            );
#endif

            emit  SignallogLineEditMessage(
                QStringLiteral("构造第[%1]块MEMORYMAP数据成功")
                    .arg(blockcnt, 0, 10)
                    .toUtf8()
                    .constData()
                );
        }

        hexStr = QByteArray::fromRawData(reinterpret_cast<const char*>(hexvailddata.constData()), hexvailddata.size()).toHex().toUpper();

        for (int i = 0; i < hexStr.length(); i += 32) {
            int end = qMin(i + 32, hexStr.length());
            formattedHex += hexStr.mid(i, end - i);
            if (end != hexStr.length()) {
                formattedHex += "\n";
            }
        }
        emit  SignallogLineEditMessage(QStringLiteral("第[%1]次发送第[%2]块内容是[\n%3]").arg(sendcnt+1).arg(blockcnt).arg(formattedHex).toUtf8().constData());
        LogInfo("[%d]",hexvailddata.size());

        high = (blockcnt >> 8) & 0xFF;
        low = blockcnt & 0xFF;
        header.append(high);
        header.append(low);
        hexvailddata = header + hexvailddata;

        cmddata = ProtocolParser::GetInstance()->PacketParserData(0,target_addr,0xF7,hexvailddata);

    } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_E1){

       // E1hexvailddata = HexFileParser:: GetInstance()->getmemoryMapData(blockcnt);

         E1hexvailddata = HexFileParser:: GetInstance()->getmemoryMapDataCopy(blockcnt);
        /*构造*/
        if((lastblockcnt != blockcnt)&&(lastblockcnt < blockcnt)){
            lastblockcnt =  blockcnt;
            memoryMap.insert((blockcnt-1)*128, E1hexvailddata);
#if 0
        LogInfo(
            QStringLiteral("构造第[%1]块MEMORYMAP数据成功")
                .arg(blockcnt, 0, 10)
                .toUtf8()
                .constData()
            );
#endif

            emit  SignallogLineEditMessage(
                QStringLiteral("构造第[%1]块MEMORYMAP数据成功")
                    .arg(blockcnt, 0, 10)
                    .toUtf8()
                    .constData()
                );
        }

        hexStr = QByteArray::fromRawData(reinterpret_cast<const char*>(E1hexvailddata.constData()), E1hexvailddata.size()).toHex().toUpper();

        for (int i = 0; i < hexStr.length(); i += 32) {
            int end = qMin(i + 32, hexStr.length());
            formattedHex += hexStr.mid(i, end - i);
            if (end != hexStr.length()) {
                formattedHex += "\n";
            }
        }
        emit  SignallogLineEditMessage(QStringLiteral("第[%1]次发送第[%2]块内容是[\n%3]").arg(sendcnt+1).arg(blockcnt).arg(formattedHex).toUtf8().constData());
        LogInfo("[%d]",E1hexvailddata.size());

        cmddata.clear();
        ploydata.clear();

        high = (blockcnt >> 8) & 0xFF;
        low = blockcnt & 0xFF;
        ploydata.append(high);
        ploydata.append(low);
        ploydata.append(E1hexvailddata);


        MDProductE1::packageData(cmddata,MDProductE1::APP_UART_OTA_GET_WRITE_DATA_CMD,ploydata);

    } else if((SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_ChargingCase || SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_T30PelvicHost || SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_T30AbdomenHost)){

       // E1hexvailddata = HexFileParser:: GetInstance()->getmemoryMapData(blockcnt);

         E1hexvailddata = HexFileParser:: GetInstance()->getmemoryMapDataCopy(blockcnt);
        /*构造*/
        if((lastblockcnt != blockcnt)&&(lastblockcnt < blockcnt)){
            lastblockcnt =  blockcnt;
            memoryMap.insert((blockcnt-1)*128, E1hexvailddata);
#if 0
        LogInfo(
            QStringLiteral("构造第[%1]块MEMORYMAP数据成功")
                .arg(blockcnt, 0, 10)
                .toUtf8()
                .constData()
            );
#endif

            emit  SignallogLineEditMessage(
                QStringLiteral("构造第[%1]块MEMORYMAP数据成功")
                    .arg(blockcnt, 0, 10)
                    .toUtf8()
                    .constData()
                );
        }

        hexStr = QByteArray::fromRawData(reinterpret_cast<const char*>(E1hexvailddata.constData()), E1hexvailddata.size()).toHex().toUpper();

        for (int i = 0; i < hexStr.length(); i += 32) {
            int end = qMin(i + 32, hexStr.length());
            formattedHex += hexStr.mid(i, end - i);
            if (end != hexStr.length()) {
                formattedHex += "\n";
            }
        }
        emit  SignallogLineEditMessage(QStringLiteral("第[%1]次发送第[%2]块内容是[\n%3]").arg(sendcnt+1).arg(blockcnt).arg(formattedHex).toUtf8().constData());
        LogInfo("[%d]",E1hexvailddata.size());

        cmddata.clear();
        ploydata.clear();

        high = (blockcnt >> 8) & 0xFF;
        low = blockcnt & 0xFF;
        ploydata.append(high);
        ploydata.append(low);
        ploydata.append(E1hexvailddata);


        MDProductT30::packageData(cmddata,MDProductT30::APP_UART_OTA_GET_WRITE_DATA_CMD,ploydata);

    }else if((SYSCOMMONINTERFACE::xPlatFormProductType >= SYSCOMMONINTERFACE::PlatFormProductType_T2)&&(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_HE2)){

    }

    hexStr = QByteArray::fromRawData(reinterpret_cast<const char*>(cmddata.constData()), cmddata.size()).toHex().toUpper();
    formattedHex.clear();
    for (int i = 0; i < hexStr.length(); i += 32) {
        int end = qMin(i + 32, hexStr.length());
        formattedHex += hexStr.mid(i, end - i);
        if (end != hexStr.length()) {
            formattedHex += "\n";
        }
    }
    emit  SignallogLineEditMessage(QStringLiteral("数据报文内容是[%1]").arg(formattedHex).toUtf8().constData());
    /*发送指令数据*/
    emit SendOtaData(cmddata);
    //pCustomBlueTooth->WriteCharacteristic(diffProductTest::GetInstance()->getwriteCharacteristic(),cmddata);
}



void otaprocess:: send_checksum_cmd()
{

    /*构造指令数据 */
    cmddata.clear();

    hexchecksum = HexFileParser:: GetInstance()->getCheckSum();

    calchecksum = calculateChecksum(memoryMap,0,totalbytes-1);

    if(hexchecksum != calchecksum){
        #if 0
        LogInfo(
            QStringLiteral("获取的检验和[%1]和传输数据计算的校验和[%2]不匹配总的字节[%3]")
                .arg(hexchecksum, 0, 10)
                .arg(calchecksum, 0, 10)
                .arg(totalbytes, 0, 10)
                .toUtf8()
                .constData()
            );
            #endif 

            emit  SignallogLineEditMessage(
                QStringLiteral("获取的检验和[%1]和传输数据计算的校验和[%2]不匹配总的字节[%3]")
                    .arg(hexchecksum, 0, 16)
                    .arg(calchecksum, 0, 16)
                    .arg(totalbytes, 0, 10)
                    .toUtf8()
                    .constData()
                );
    }else{
        #if 0
        LogInfo(
            QStringLiteral("获取的检验和[%1]和传输数据计算的校验和[%2]匹配成功")
                .arg(hexchecksum, 0, 10)
                .arg(calchecksum, 0, 10)
                .toUtf8()
                .constData()
            );
        #endif

            emit  SignallogLineEditMessage(
                QStringLiteral("获取的检验和[%1]和传输数据计算的校验和[%2]匹配成功")
                    .arg(hexchecksum, 0, 16)
                    .arg(calchecksum, 0, 16)
                    .toUtf8()
                    .constData()
                );
    }

    #if 0
    LogInfo(
        QStringLiteral("第[%1]次发送写入数据的检验和是[%2]指令")
            .arg(sendcnt+1, 0, 10)
            .arg(calchecksum, 0, 10)
            .toUtf8()
            .constData()
        );
    #endif 

    emit  SignallogLineEditMessage(
        QStringLiteral("第[%1]次发送写入数据的检验和是[%2]指令")
            .arg(sendcnt+1, 0, 10)
            .arg(calchecksum, 0, 16)
            .toUtf8()
            .constData()
        );

    cmddata.append((calchecksum>>24)&0xff);
    cmddata.append((calchecksum>>16)&0xff);
    cmddata.append((calchecksum>>8)&0xff);
    cmddata.append((calchecksum>>0)&0xff);

    /*将指令数据按照协议打包*/


    if(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_P3){
        cmddata = ProtocolParser::GetInstance()->PacketParserData(0,target_addr,0xF8,cmddata);
    } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_E1){

        cmddata.clear();
        ploydata.clear();

        ploydata.append((calchecksum>>24)&0xff);
        ploydata.append((calchecksum>>16)&0xff);
        ploydata.append((calchecksum>>8)&0xff);
        ploydata.append((calchecksum>>0)&0xff);

        MDProductE1::packageData(cmddata,MDProductE1::APP_UART_OTA_GET_CHECK_DATASUM_CMD,ploydata);

    } else if((SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_ChargingCase || SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_T30PelvicHost || SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_T30AbdomenHost)){

        cmddata.clear();
        ploydata.clear();

        ploydata.append((calchecksum>>24)&0xff);
        ploydata.append((calchecksum>>16)&0xff);
        ploydata.append((calchecksum>>8)&0xff);
        ploydata.append((calchecksum>>0)&0xff);

        MDProductT30::packageData(cmddata,MDProductT30::APP_UART_OTA_GET_CHECK_DATASUM_CMD,ploydata);

    }else if((SYSCOMMONINTERFACE::xPlatFormProductType >= SYSCOMMONINTERFACE::PlatFormProductType_T2)&&(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_HE2)){

    }
    /*发送指令数据*/
    emit SendOtaData(cmddata);
    //pCustomBlueTooth->WriteCharacteristic(diffProductTest::GetInstance()->getwriteCharacteristic(),cmddata);
}


void otaprocess:: send_boottoapp_cmd()
{

    /*构造指令数据 */
    cmddata.clear();
    #if 0
    LogInfo(
        QStringLiteral("第[%1]次发送跳转到APP指令")
            .arg(sendcnt+1, 0, 10)
            .toUtf8()
            .constData()
        );
    #endif
    emit  SignallogLineEditMessage(
        QStringLiteral("第[%1]次发送跳转到APP指令")
            .arg(sendcnt+1, 0, 10)
            .toUtf8()
            .constData()
        );

    /*将指令数据按照协议打包*/



    if(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_P3){
            cmddata = ProtocolParser::GetInstance()->PacketParserData(0,target_addr,0xF9,cmddata);
    } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_E1){

        cmddata.clear();
        ploydata.clear();
        MDProductE1::packageData(cmddata,MDProductE1::APP_UART_OTA_GET_BOOTTOAPP_CMD,ploydata);

    } else if((SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_ChargingCase || SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_T30PelvicHost || SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_T30AbdomenHost)){

        cmddata.clear();
        ploydata.clear();
        MDProductT30::packageData(cmddata,MDProductT30::APP_UART_OTA_GET_BOOTTOAPP_CMD,ploydata);

    }else if((SYSCOMMONINTERFACE::xPlatFormProductType >= SYSCOMMONINTERFACE::PlatFormProductType_T2)&&(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_HE2)){

    }
    /*发送指令数据*/
    emit SendOtaData(cmddata);
    //pCustomBlueTooth->WriteCharacteristic(diffProductTest::GetInstance()->getwriteCharacteristic(),cmddata);
}


void otaprocess:: set_process_step(int step)
{
    otarpocessstep = step;
}

void otaprocess:: set_handshake_resault(int res)
{
    waithandshakeresault = res;
}

void otaprocess:: set_apptoboot_resault(int res)
{
    waitapptobootres = res;
}

void otaprocess:: set_seed_res(int res)
{
    waitseedres = res;
}

void otaprocess:: set_keys_res(int res)
{
    getkeysres = res;
}

void otaprocess:: set_startaddr_res(int res)
{
    startaddrres = res;
}

void otaprocess:: set_totalbyte_res(int res)
{
    totalbytesres = res;
}

void otaprocess:: set_earseflash_res(int res)
{
    earseflashres = res;
}

void otaprocess:: set_writeblock_res(int block,int datares)
{
    blockres = block;
    blockdatares = datares;
}

void otaprocess:: set_checksum_res(int res)
{
    checksumres = res;
}

void otaprocess:: set_boottoapp_res(int res)
{
    boottoappres = res;
}


void otaprocess:: otahandshakewait()
{
    if(timeoutcount++>=((over_time)/thread_time)){
        timeoutcount = 0;
        #if 0
        LogInfo(
            QStringLiteral("第[%1]次升级握手指令响应超时-升级失败")
                .arg(sendcnt+1, 0, 10)
                .toUtf8()
                .constData()
            );
        #endif 

        if(++sendcnt>= resend_times){
            
            otarpocessstep = default_value;
            emit SignallogLineEditMessage(
                QStringLiteral("第[%1]次升级握手指令响应超过次数-本次升级失败")
                    .arg(sendcnt, 0, 10)
                    .toUtf8()
                    .constData()
                );
            sendcnt = 0;
        } else {
            emit SignallogLineEditMessage(
                QStringLiteral("第[%1]次升级握手指令响应超时")
                    .arg(sendcnt, 0, 10)
                    .toUtf8()
                    .constData()
                );
            otarpocessstep = OTA_HAND_SHAKE;
        }
    } else {
        if(waithandshakeresault == 1){
            #if 0
            LogInfo(
                QStringLiteral("第[%1]次升级握手指令响应成功")
                    .arg(sendcnt+1, 0, 10)
                    .toUtf8()
                    .constData()
                );
                #endif
                emit SignallogLineEditMessage(
                    QStringLiteral("第[%1]次升级握手指令响应成功")
                        .arg(sendcnt+1, 0, 10)
                        .toUtf8()
                        .constData()
                    );
                    sendcnt = 0;
            timeoutcount = 0;
            otarpocessstep = OTA_APP_TO_BOOT;
            //otarpocessstep = OTA_SEND_CHECKSUM;
        } else if(waithandshakeresault == 0){
            waithandshakeresault = default_value;
            if(++sendcnt>= resend_times){
                
                otarpocessstep = default_value;
                emit SignallogLineEditMessage(
                    QStringLiteral("第[%1]次升级握手指令响应超过次数-本次升级失败")
                        .arg(sendcnt, 0, 10)
                        .toUtf8()
                        .constData()
                    );
                    sendcnt = 0;
            } else {
                otarpocessstep = OTA_HAND_SHAKE;
                emit SignallogLineEditMessage(
                    QStringLiteral("第[%1]次升级握手指令响应失败")
                        .arg(sendcnt, 0, 10)
                        .toUtf8()
                        .constData()
                    );
            }
            timeoutcount = 0;

        } else {

        }
    }

}




void otaprocess:: otaapptobootwait()
{
    if(timeoutcount++>=((over_time)/thread_time)){
        timeoutcount = 0;
        #if 0
        LogInfo(
            QStringLiteral("第[%1]次跳转到BOOT反馈指令响应超时-升级失败")
                .arg(sendcnt+1, 0, 10)
                .toUtf8()
                .constData()
            );
        #endif
            if(++sendcnt>= resend_times){
               
                otarpocessstep = default_value;
                emit SignallogLineEditMessage(
                    QStringLiteral("第[%1]次跳转到BOOT反馈指令响应超过次数-本次升级失败")
                        .arg(sendcnt, 0, 10)
                        .toUtf8()
                        .constData()
                    );
                sendcnt = 0;
            } else {
                otarpocessstep = OTA_APP_TO_BOOT;
                emit SignallogLineEditMessage(
                    QStringLiteral("第[%1]次跳转到BOOT反馈指令响应超时")
                        .arg(sendcnt, 0, 10)
                        .toUtf8()
                        .constData()
                    );
            }
    } else {
        if(waitapptobootres == 1){
            #if 0
            LogInfo(
                QStringLiteral("第[%1]次跳转到BOOT反馈指令响应成功")
                    .arg(sendcnt+1, 0, 10)
                    .toUtf8()
                    .constData()
                );
            #endif
            emit SignallogLineEditMessage(
                QStringLiteral("第[%1]次跳转到BOOT反馈指令响应成功")
                    .arg(sendcnt+1, 0, 10)
                    .toUtf8()
                    .constData()
                );
                sendcnt = 0;
            timeoutcount = 0;
            otarpocessstep = OTA_GET_SEEK;
        } else if(waitapptobootres == 0){

            waitapptobootres = default_value;
            if(++sendcnt>= resend_times){
                
                otarpocessstep = default_value;
                emit SignallogLineEditMessage(
                    QStringLiteral("第[%1]次跳转到BOOT反馈指令响应超过次数-本次升级失败")
                        .arg(sendcnt, 0, 10)
                        .toUtf8()
                        .constData()
                    );
                    sendcnt = 0;
            } else {
                otarpocessstep = OTA_APP_TO_BOOT;
                emit SignallogLineEditMessage(
                    QStringLiteral("第[%1]次跳转到BOOT反馈指令响应失败")
                        .arg(sendcnt, 0, 10)
                        .toUtf8()
                        .constData()
                    );

            }
            timeoutcount = 0;

        } else {

        }
    }

}


void otaprocess:: otagetseekwait()
{
    if(timeoutcount++>=((over_time)/thread_time)){
        timeoutcount = 0;
        #if 0
        LogInfo(
            QStringLiteral("第[%1]次获取种子反馈指令响应超时-升级失败")
                .arg(sendcnt+1, 0, 10)
                .toUtf8()
                .constData()
            );
        #endif


            if(++sendcnt>= resend_times){
                
                otarpocessstep = default_value;
                emit SignallogLineEditMessage(
                    QStringLiteral("第[%1]次获取种子反馈指令响应超过次数-本次升级失败")
                        .arg(sendcnt, 0, 10)
                        .toUtf8()
                        .constData()
                    );
                    sendcnt = 0;
            } else {
                otarpocessstep = OTA_GET_SEEK;
                emit SignallogLineEditMessage(
                    QStringLiteral("第[%1]次获取种子反馈指令响应超时")
                        .arg(sendcnt, 0, 10)
                        .toUtf8()
                        .constData()
                    );
            }
    } else {
        if(waitseedres != default_value){
            #if 0
            LogInfo(
                QStringLiteral("第[%1]次获取种子反馈指令响应成功")
                    .arg(sendcnt+1, 0, 10)
                    .toUtf8()
                    .constData()
                );
            #endif
            emit SignallogLineEditMessage(
                QStringLiteral("第[%1]次获取种子反馈指令响应成功")
                    .arg(sendcnt+1, 0, 10)
                    .toUtf8()
                    .constData()
                );
                sendcnt = 0;
            timeoutcount = 0;
            otarpocessstep = OTA_SEND_KEYS;
        }  else {


        }
    }

}


void otaprocess:: otagetkeywait()
{
    if(timeoutcount++>=((over_time)/thread_time)){
        timeoutcount = 0;
        #if 0
        LogInfo(
            QStringLiteral("第[%1]次获取密钥比对反馈指令响应超时-升级失败")
                .arg(sendcnt+1, 0, 10)
                .toUtf8()
                .constData()
            );
        #endif
            if(++sendcnt>= resend_times){
                
                otarpocessstep = default_value;
                emit SignallogLineEditMessage(
                    QStringLiteral("第[%1]次获取密钥比对反馈指令响应超过次数-本次升级失败")
                        .arg(sendcnt, 0, 10)
                        .toUtf8()
                        .constData()
                    );
                sendcnt = 0;
            } else {
                otarpocessstep = OTA_SEND_KEYS;
                emit SignallogLineEditMessage(
                    QStringLiteral("第[%1]次获取密钥比对反馈指令响应超时")
                        .arg(sendcnt, 0, 10)
                        .toUtf8()
                        .constData()
                    );
            }
    } else {
        if(getkeysres == 1){
            #if 0
            LogInfo(
                QStringLiteral("第[%1]次获取密钥比对反馈指令响应成功")
                    .arg(sendcnt+1, 0, 10)
                    .toUtf8()
                    .constData()
                );
            #endif
            emit SignallogLineEditMessage(
                QStringLiteral("第[%1]次获取密钥比对反馈指令响应成功")
                    .arg(sendcnt+1, 0, 10)
                    .toUtf8()
                    .constData()
                );
                sendcnt = 0;
            timeoutcount = 0;
            otarpocessstep = OTA_SEND_START_ADDR;
        } else if(getkeysres == 0){
            getkeysres = default_value;
            if(++sendcnt>= resend_times){
                
                otarpocessstep = default_value;
                emit SignallogLineEditMessage(
                    QStringLiteral("第[%1]次获取密钥比对反馈指令响应超过次数-本次升级失败")
                        .arg(sendcnt, 0, 10)
                        .toUtf8()
                        .constData()
                    );
                sendcnt = 0;
            } else {
                emit SignallogLineEditMessage(
                    QStringLiteral("第[%1]次获取密钥比对反馈指令响应失败")
                        .arg(sendcnt, 0, 10)
                        .toUtf8()
                        .constData()
                    );
                otarpocessstep = OTA_SEND_KEYS;
            }
            timeoutcount = 0;
        } else {

        }
    }

}

void otaprocess:: otagetstartaddrwait()
{
    if(timeoutcount++>=((over_time)/thread_time)){
        timeoutcount = 0;
        #if 0
        LogInfo(
            QStringLiteral("第[%1]次获取开始地址反馈指令响应超时-升级失败")
                .arg(sendcnt+1, 0, 10)
                .toUtf8()
                .constData()
            );
        #endif
            if(++sendcnt>= resend_times){
                
                otarpocessstep = default_value;
                emit SignallogLineEditMessage(
                    QStringLiteral("第[%1]次获取开始地址反馈指令响应超过次数-升级失败")
                        .arg(sendcnt, 0, 10)
                        .toUtf8()
                        .constData()
                    );
                sendcnt = 0;
            } else {
                emit SignallogLineEditMessage(
                    QStringLiteral("第[%1]次获取开始地址反馈指令响应超过超时")
                        .arg(sendcnt, 0, 10)
                        .toUtf8()
                        .constData()
                    );
                otarpocessstep = OTA_SEND_START_ADDR;
            }
    } else {
        if(startaddrres == 1){
            #if 0
            LogInfo(
                QStringLiteral("第[%1]次获取开始地址反馈指令响应成功")
                    .arg(sendcnt+1, 0, 10)
                    .toUtf8()
                    .constData()
                );
            #endif
            emit SignallogLineEditMessage(
                QStringLiteral("第[%1]次获取开始地址反馈指令响应成功")
                    .arg(sendcnt+1, 0, 10)
                    .toUtf8()
                    .constData()
                );
                sendcnt = 0;
            timeoutcount = 0;
            otarpocessstep = OTA_SEND_TOTAL_SIZE;
        } else if(startaddrres == 0){
            startaddrres = default_value;
            if(++sendcnt>= resend_times){
               
                otarpocessstep = default_value;
                emit SignallogLineEditMessage(
                    QStringLiteral("第[%1]次获取开始地址反馈指令响应超过次数-升级失败")
                        .arg(sendcnt, 0, 10)
                        .toUtf8()
                        .constData()
                    );
                sendcnt = 0;
            } else {
                emit SignallogLineEditMessage(
                    QStringLiteral("第[%1]次获取开始地址反馈指令响应失败")
                        .arg(sendcnt, 0, 10)
                        .toUtf8()
                        .constData()
                    );
                otarpocessstep = OTA_SEND_START_ADDR;
            }
            timeoutcount = 0;
        } else {

        }
    }

}


void otaprocess:: otagettotalsizewait()
{
    if(timeoutcount++>=((over_time)/thread_time)){
        timeoutcount = 0;
        #if 0
        LogInfo(
            QStringLiteral("第[%1]次获取升级大小反馈指令响应超时-升级失败")
                .arg(sendcnt+1, 0, 10)
                .toUtf8()
                .constData()
            );
        #endif
            if(++sendcnt>= resend_times){
                
                otarpocessstep = default_value;
                emit SignallogLineEditMessage(
                    QStringLiteral("第[%1]次获取升级大小反馈指令响应超过次数-本次升级失败")
                        .arg(sendcnt, 0, 10)
                        .toUtf8()
                        .constData()
                    );
                sendcnt = 0;
            } else {
                otarpocessstep = OTA_SEND_TOTAL_SIZE;
                emit SignallogLineEditMessage(
                    QStringLiteral("第[%1]次获取升级大小反馈指令响应超时")
                        .arg(sendcnt, 0, 10)
                        .toUtf8()
                        .constData()
                    );
            }
    } else {
        if(totalbytesres == 1){
            #if 0
            LogInfo(
                QStringLiteral("第[%1]次获取升级大小反馈指令响应成功")
                    .arg(sendcnt+1, 0, 10)
                    .toUtf8()
                    .constData()
                );
                #endif
                emit SignallogLineEditMessage(
                    QStringLiteral("第[%1]次获取升级大小反馈指令响应成功")
                        .arg(sendcnt+1, 0, 10)
                        .toUtf8()
                        .constData()
                    );
                    sendcnt = 0;
            timeoutcount = 0;
            otarpocessstep = OTA_SEND_EARSE_FLASH;
        } else if(totalbytesres == 0){

            totalbytesres = default_value;
            if(++sendcnt>= resend_times){
                
                otarpocessstep = default_value;
                emit SignallogLineEditMessage(
                    QStringLiteral("第[%1]次获取升级大小反馈指令响应超过次数-本次升级失败")
                        .arg(sendcnt, 0, 10)
                        .toUtf8()
                        .constData()
                    );
                sendcnt = 0;
            } else {
                otarpocessstep = OTA_SEND_TOTAL_SIZE;
                emit SignallogLineEditMessage(
                    QStringLiteral("第[%1]次获取升级大小反馈指令响应失败")
                        .arg(sendcnt, 0, 10)
                        .toUtf8()
                        .constData()
                    );

            }
            timeoutcount = 0;

        } else {

        }
    }

}


void otaprocess:: otagetearseflashwait()
{
    // 擦除 Flash 可能较久，充电盒等待 10s 再超时；擦除成功后再进入发包
    const int eraseWaitLimit =
        ((SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_ChargingCase || SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_T30PelvicHost || SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_T30AbdomenHost))
            ? (10000 / thread_time) : (over_time / thread_time);
    if(timeoutcount++>=eraseWaitLimit){
        timeoutcount = 0;
        #if 0
        LogInfo(
            QStringLiteral("第[%1]次擦除flash反馈指令响应超时-升级失败")
                .arg(sendcnt+1, 0, 10)
                .toUtf8()
                .constData()
            );
            #endif
            if(++sendcnt>= resend_times){
               
                otarpocessstep = default_value;
                emit SignallogLineEditMessage(
                    QStringLiteral("第[%1]次擦除flash反馈指令响应超过次数-本次升级失败")
                        .arg(sendcnt, 0, 10)
                        .toUtf8()
                        .constData()
                    );
                sendcnt = 0;
            } else {
                otarpocessstep = OTA_SEND_EARSE_FLASH;
                emit SignallogLineEditMessage(
                    QStringLiteral("第[%1]次擦除flash反馈指令响应超时")
                        .arg(sendcnt, 0, 10)
                        .toUtf8()
                        .constData()
                    );
            }
    } else {
        if(earseflashres == 1){
    
                emit SignallogLineEditMessage(
                    QStringLiteral("第[%1]次擦除flash反馈指令响应成功")
                        .arg(sendcnt+1, 0, 10)
                        .toUtf8()
                        .constData()
                    );
                    sendcnt = 0;
            timeoutcount = 0;
            otarpocessstep = OTA_SEND_BLOCK_DATA;
        } else if(earseflashres == 0){
            earseflashres = default_value;
            if(++sendcnt>= resend_times){
               
                otarpocessstep = default_value;
                emit SignallogLineEditMessage(
                    QStringLiteral("第[%1]次擦除flash反馈指令响应超过次数-本次升级失败")
                        .arg(sendcnt, 0, 10)
                        .toUtf8()
                        .constData()
                    );
                sendcnt = 0;
            } else {
                emit SignallogLineEditMessage(
                    QStringLiteral("第[%1]次擦除flash反馈指令响应失败")
                        .arg(sendcnt, 0, 10)
                        .toUtf8()
                        .constData()
                    );
                otarpocessstep = OTA_SEND_EARSE_FLASH;
            }
            timeoutcount = 0;

        } else if (earseflashres == 2){

            timeoutcount = 0;
            emit SignallogLineEditMessage(
                QStringLiteral("第[%1]次擦除flash反馈指令正在擦除中")
                    .arg(sendcnt, 0, 10)
                    .toUtf8()
                    .constData()
                );

        }else{

        }
    }

}

void otaprocess:: otagetblockdatawait()
{
    // 充电盒写 Flash 应答可能较慢；超时加长，T30 协议帧不变
    const int blockWaitLimit =
        ((SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_ChargingCase || SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_T30PelvicHost || SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_T30AbdomenHost))
            ? (3000 / thread_time) : (over_time / thread_time);
    if(timeoutcount++>=blockWaitLimit){
        timeoutcount = 0;
        #if 0
        LogInfo(
            QStringLiteral("第[%1]次写入第[%2]块数据反馈指令响应超时-升级失败")
                .arg(sendcnt+1, 0, 10)
                .arg(blockcnt, 0, 10)
                .toUtf8()
                .constData()
            );
        #endif
            if(++sendcnt>= resend_times){
               
                otarpocessstep = default_value;
                emit SignallogLineEditMessage(
                    QStringLiteral("第[%1]次写入第[%2]块数据反馈指令响应超过次数-本次升级失败")
                        .arg(sendcnt, 0, 10)
                        .arg(blockcnt, 0, 10)
                        .toUtf8()
                        .constData()
                    );
                    sendcnt = 0;
            } else {
                emit SignallogLineEditMessage(
                    QStringLiteral("第[%1]次写入第[%2]块数据反馈指令响应超时")
                        .arg(sendcnt, 0, 10)
                        .arg(blockcnt, 0, 10)
                        .toUtf8()
                        .constData()
                    );
                otarpocessstep = OTA_SEND_BLOCK_DATA;
            }
    } else {
        if(blockdatares == 1){
            #if 0
            LogInfo(
                QStringLiteral("第[%1]次写入第[%2]块数据反馈指令响应成功")
                    .arg(sendcnt+1, 0, 10)
                    .arg(blockcnt-1, 0, 10)
                    .toUtf8()
                    .constData()
                );
            #endif
            emit SignallogLineEditMessage(
                QStringLiteral("第[%1]次写入第[%2]块数据反馈指令响应成功")
                    .arg(sendcnt+1, 0, 10)
                    .arg(blockcnt, 0, 10)
                    .toUtf8()
                    .constData()
                );
            /*回复成功的时候 偏移*/
            blockcnt  =  blockres;
            
            timeoutcount = 0;
            sendcnt = 0;
            if(blockcnt == (totalbytes/128)){
                otarpocessstep = OTA_SEND_CHECKSUM;
            } else {
                otarpocessstep = OTA_SEND_BLOCK_DATA;
            }
            //blockres++;
            blockdatares = default_value;
            blockcnt++;
            
        } else if(blockdatares == 0){
            /*回复失败的时候重传改成 */
            blockcnt  =  blockres;

            blockdatares = default_value;
            if(++sendcnt>= resend_times){
                
                otarpocessstep = default_value;
                emit SignallogLineEditMessage(
                    QStringLiteral("第[%1]次写入第[%2]块数据反馈指令响应超时-本次升级失败")
                        .arg(sendcnt, 0, 10)
                        .arg(blockcnt, 0, 10)
                        .toUtf8()
                        .constData()
                    );
                    sendcnt = 0;
            } else {
                //otarpocessstep = OTA_HAND_SHAKE;
                emit SignallogLineEditMessage(
                    QStringLiteral("第[%1]次写入第[%2]块数据反馈指令响应失败")
                        .arg(sendcnt, 0, 10)
                        .arg(blockcnt, 0, 10)
                        .toUtf8()
                        .constData()
                    );
            }
            timeoutcount = 0;
        } else {

        }
    }

}


void otaprocess:: otagetchecksumwait()
{
    if(timeoutcount++>=((over_time)/thread_time)){
        timeoutcount = 0;
        #if 0
        LogInfo(
            QStringLiteral("第[%1]次检验升级数据反馈指令响应超时-升级失败")
                .arg(sendcnt+1, 0, 10)
                .toUtf8()
                .constData()
            );
        #endif
            if(++sendcnt>= resend_times){
                
                otarpocessstep = default_value;
                emit SignallogLineEditMessage(
                    QStringLiteral("第[%1]次检验升级数据反馈指令响应超过次数-本次升级失败")
                        .arg(sendcnt, 0, 10)
                        .toUtf8()
                        .constData()
                    );
                sendcnt = 0;
            } else {
                otarpocessstep = OTA_SEND_CHECKSUM;
                emit SignallogLineEditMessage(
                    QStringLiteral("第[%1]次检验升级数据反馈指令响应超时")
                        .arg(sendcnt, 0, 10)
                        .toUtf8()
                        .constData()
                    );
            }
    } else {
        if(checksumres == 1){
            #if 0
            LogInfo(
                QStringLiteral("第[%1]次检验升级数据反馈指令响应成功")
                    .arg(sendcnt+1, 0, 10)
                    .toUtf8()
                    .constData()
                );
                #endif
                emit SignallogLineEditMessage(
                    QStringLiteral("第[%1]次检验升级数据反馈指令响应成功")
                        .arg(sendcnt+1, 0, 10)
                        .toUtf8()
                        .constData()
                    );
                    sendcnt = 0;
            timeoutcount = 0;
            otarpocessstep = OTA_SEND_BOOT_TOAPP;
        } else if(checksumres == 0){
            checksumres = default_value;
            if(++sendcnt>= resend_times){
                
                otarpocessstep = default_value;
                emit SignallogLineEditMessage(
                    QStringLiteral("第[%1]次检验升级数据反馈指令响应超过次数-本次升级失败")
                        .arg(sendcnt, 0, 10)
                        .toUtf8()
                        .constData()
                    );
                    sendcnt = 0;
            } else {
                otarpocessstep = OTA_HAND_SHAKE;
                emit SignallogLineEditMessage(
                    QStringLiteral("第[%1]次检验升级数据反馈指令响应失败")
                        .arg(sendcnt, 0, 10)
                        .toUtf8()
                        .constData()
                    );
            }
            timeoutcount = 0;
        } else {

        }
    }

}


void otaprocess:: otagetboottoappwait()
{
    if(timeoutcount++>=((over_time)/thread_time)){
        timeoutcount = 0;
        #if 0
        LogInfo(
            QStringLiteral("第[%1]次跳转到APP反馈指令响应超时-升级失败")
                .arg(sendcnt+1, 0, 10)
                .toUtf8()
                .constData()
            );
            #endif
            if(++sendcnt>= resend_times){
                
                otarpocessstep = default_value;
                emit SignallogLineEditMessage(
                    QStringLiteral("第[%1]次跳转到APP反馈指令响应超过次数-本次升级失败")
                        .arg(sendcnt, 0, 10)
                        .toUtf8()
                        .constData()
                    );
                    sendcnt = 0;

            } else {
                emit SignallogLineEditMessage(
                    QStringLiteral("第[%1]次跳转到APP反馈指令响应超时")
                        .arg(sendcnt, 0, 10)
                        .toUtf8()
                        .constData()
                    );
                otarpocessstep = OTA_SEND_BOOT_TOAPP;
            }
    } else {
        if(boottoappres == 1){
            #if 0
            LogInfo(
                QStringLiteral("第[%1]次跳转到APP反馈指令响应成功-升级结束")
                    .arg(sendcnt+1, 0, 10)
                    .toUtf8()
                    .constData()
                );
            #endif 
            emit SignallogLineEditMessage(
                QStringLiteral("第[%1]次跳转到APP反馈指令响应成功-本次升级成功")
                    .arg(sendcnt+1, 0, 10)
                    .toUtf8()
                    .constData()
                );
                sendcnt = 0;
            timeoutcount = 0;
            otarpocessstep = default_value;
        } else if(boottoappres == 0){
            boottoappres = default_value;
            if(++sendcnt>= resend_times){
                
                otarpocessstep = default_value;
                emit SignallogLineEditMessage(
                    QStringLiteral("第[%1]次跳转到APP反馈指令响应超过次数-本次升级失败")
                        .arg(sendcnt, 0, 10)
                        .toUtf8()
                        .constData()
                    );
                sendcnt = 0;
            } else {
                otarpocessstep = OTA_SEND_BOOT_TOAPP;
                emit SignallogLineEditMessage(
                    QStringLiteral("第[%1]次跳转到APP反馈指令响应失败")
                        .arg(sendcnt, 0, 10)
                        .toUtf8()
                        .constData()
                    );
            }
            timeoutcount = 0;

        } else {

        }
    }

}



void otaprocess::run()
{
   

    while(1) {
        msleep(thread_time);
        switch(otarpocessstep){
            case OTA_HAND_SHAKE: send_otahandleshake_cmd();otarpocessstep = OTA_HAND_SHAKE_WAIT;break;
            case OTA_HAND_SHAKE_WAIT: otahandshakewait();break;

            case OTA_APP_TO_BOOT:send_apptoboot_cmd();otarpocessstep = OTA_APP_TO_BOOT_WAIT;break;
            case OTA_APP_TO_BOOT_WAIT:otaapptobootwait();break;
            
            case OTA_GET_SEEK:send_getseek_cmd();otarpocessstep = OTA_GET_SEEK_WAIT;break;
            case OTA_GET_SEEK_WAIT:otagetseekwait();break;

            case OTA_SEND_KEYS:send_keys_cmd();otarpocessstep = OTA_SEND_KEYS_WAIT;break;
            case OTA_SEND_KEYS_WAIT:otagetkeywait();break;

            case OTA_SEND_START_ADDR:send_startaddr_cmd();otarpocessstep = OTA_SEND_START_ADDR_WAIT;break;
            case OTA_SEND_START_ADDR_WAIT:otagetstartaddrwait();break;

            case OTA_SEND_TOTAL_SIZE:send_totalsize_cmd();otarpocessstep = OTA_SEND_TOTAL_SIZE_WAIT;break;
            case OTA_SEND_TOTAL_SIZE_WAIT:otagettotalsizewait();break;

            case OTA_SEND_EARSE_FLASH:send_earseflash_cmd();otarpocessstep = OTA_SEND_EARSE_FLASH_WAIT;break;
            case OTA_SEND_EARSE_FLASH_WAIT:otagetearseflashwait();break;

            case OTA_SEND_BLOCK_DATA:send_blockdata_cmd();otarpocessstep = OTA_SEND_BLOCK_DATA_WAIT;break;
            case OTA_SEND_BLOCK_DATA_WAIT:otagetblockdatawait();break;

            case OTA_SEND_CHECKSUM:send_checksum_cmd();otarpocessstep = OTA_SEND_CHECKSUM_WAIT;break;
            case OTA_SEND_CHECKSUM_WAIT:otagetchecksumwait();break;

            case OTA_SEND_BOOT_TOAPP:send_boottoapp_cmd();otarpocessstep = OTA_SEND_BOOT_TOAPP_WAIT;break;
            case OTA_SEND_BOOT_TOAPP_WAIT:otagetboottoappwait();break;
        

            case OTA_SEND_TEST_CMD: send_test_cmd();break;

        }
        //LogInfo("otaprocessrun");
    }

}



quint32 otaprocess:: Decode_Key_Calculate(quint32 u32Decode_Seed)
{
	uint8_t Seed[4];
	uint8_t Const[4];
	uint8_t Key1[4];
	uint8_t Key2[4];
	uint8_t Key[4];
	uint8_t i;
	uint8_t j = 3;
	uint32_t wKey;

	Seed[0] = (uint8_t)((u32Decode_Seed & 0xff000000) >> 24);		// Decode_Seed即32位种子数据
	Seed[1] = (uint8_t)((u32Decode_Seed & 0x00ff0000) >> 16);
	Seed[2] = (uint8_t)((u32Decode_Seed & 0x0000ff00) >> 8);
	Seed[3] = (uint8_t)( u32Decode_Seed & 0x000000ff);

	Const[3] = (uint8_t)((0x20130116& 0xff000000) >> 24);		
	Const[2] = (uint8_t)((0x20130116& 0x00ff0000) >> 16);
	Const[1] = (uint8_t)((0x20130116& 0x0000ff00) >> 8);
	Const[0] = (uint8_t)( 0x20130116& 0x000000ff);
	
	for(i = 0; i < 4; i++)
	{
		Key1[i] = Seed[i] ^ Const[i];
		Key2[i] = Seed[j] ^ Const[i];
		Key[i] = (uint8_t)(Key1[i] + Key2[i]);
		j--;
	}
	
	wKey = ((((uint32_t)Key[3])&0x000000ff)+((uint32_t)(Key[2] << 8)&0x0000ff00)
				+((uint32_t)(Key[1]<<16)&0x00ff0000)+((uint32_t)(Key[0]<<24)&0xff000000));        
	return wKey;	//返回秘钥
}

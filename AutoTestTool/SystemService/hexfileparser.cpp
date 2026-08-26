#include "SystemService/hexfileparser.h"
#include "SystemService/logutil.h"
#include "SystemService/otaprocess.h "
#include <QDebug>
#include <QThread>

#include "global.h"

HexFileParser::HexFileParser(QObject *parent) : QObject(parent),
    startAddress(0xFFFFFFFF), endAddress(0), programSize(0)
{
     memoryMap.clear();
     init_once = 0;
     startAddress = 0;
     startdataoffsetAddress= 0;
     startOffsetAddress= 0;
     endAddress= 0;
     fillstartAddress= 0;
     filloffsetAddress= 0;
     programSize= 0;
     checksumtotalfile= 0;

}

void  HexFileParser::parainit()
{
    memoryMap.clear();
    init_once = 0;
    startAddress = 0;
    startdataoffsetAddress= 0;
    startOffsetAddress= 0;
    endAddress= 0;
    fillstartAddress= 0;
    filloffsetAddress= 0;
    programSize= 0;
    checksumtotalfile= 0;
}


HexFileParser*  HexFileParser::GetInstance()
{
    static HexFileParser* ins = nullptr;
    if(ins == nullptr){
        ins = new HexFileParser;
    }
    return ins;
}

bool HexFileParser::verifyChecksum(const QByteArray &data, quint8 checksum)
{
    quint8 sum = 0;
    for (char byte : data) {
        sum += static_cast<quint8>(byte);
    }
    sum = ~sum + 1;
    return sum == checksum;
}


QMap<quint32, QByteArray> HexFileParser::getMemoryMap() const
{
    return memoryMap;
}

quint32 HexFileParser::getStartAddress() const
{
    return startAddress;
}

quint32 HexFileParser::getEndAddress() const
{
    return endAddress;
}

quint32 HexFileParser::getProgramSize() const
{
    return programSize;
}

quint32 HexFileParser::getCheckSum() const
{
    //LogInfo(QStringLiteral("获取检验和内容是[%1]").arg(checksumtotalfile, 0, 10).toUtf8().constData());
    return checksumtotalfile;
}



bool HexFileParser::parseLine(const QString &line)
{

    QByteArray memhexdata;
    // 去除起始冒号
    QString hexData = line.mid(1);
    QByteArray bytes = QByteArray::fromHex(hexData.toLatin1());
    QString hexstr;
    int block;
    quint32 fullAddress = 0;
    /*HEX文件最小一包长度是5个字节 */
    if (bytes.size() < 5) {
        LogInfo("imlete a frame data");
        return false;
    }
    /*数据长度 */
    quint8 byteCount = static_cast<quint8>(bytes.at(0));
    /*偏移地址位置*/
    quint32 address = ((static_cast<quint8>(bytes.at(1)))<<8 | static_cast<quint8>(bytes.at(2)));


    quint8 recordType = static_cast<quint8>(bytes.at(3));
    /*验证校验和*/
    quint8 checksum = static_cast<quint8>(bytes[bytes.size()-1]);
    if (!verifyChecksum(bytes.left(bytes.size()-1), checksum)) {
        qWarning() << "Checksum error in HEX line:" << line;
        //LogInfo("[%s]linecrcerror",line);

        emit SignallogLineEditMessage( QStringLiteral("[%1]CRC检验错误")
                                            .arg(line)
                                            .toUtf8()
                                            .constData());
        return false;
    }
    /*取出类型后面的数据 */
    QByteArray data = bytes.mid(4, byteCount);


    //QThread::msleep(10);

    switch (recordType) {
    case 0x00: // 数据记录
    {
        quint32 baseAddress = 0;
        //if (memoryMap.contains(0xFFFFFFFF)) {
           // QByteArray data2 = memoryMap.value(0xFFFFFFFF);
           // baseAddress = *reinterpret_cast<const quint32*>(data2.constData());
            if(init_once == 0){


                #if 0
                LogInfo(
                    QStringLiteral("起始地址是[%1]")
                        .arg(startAddress, 0, 16)
                        .toUtf8()
                        .constData()
                    );
                #endif

                if(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_P3){
                    startAddress = startOffsetAddress+address;

                    fullAddress = startAddress;

                    startdataoffsetAddress = address;

                } else if((SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_E1)
                    || ((SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_ChargingCase || SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_T30PelvicHost || SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_T30AbdomenHost))){
                    // 充电盒通信协议为 T30；起始地址仍计入扩展线性地址，避免写错 Flash
                    startAddress = startOffsetAddress + address;
                    fullAddress = startAddress;
                    startdataoffsetAddress = address;

                }else if((SYSCOMMONINTERFACE::xPlatFormProductType >= SYSCOMMONINTERFACE::PlatFormProductType_T2)&&(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_HE2)){

                }

                emit SignallogLineEditMessage(   QStringLiteral("文件起始地址是[%1]")
                .arg(startAddress, 0, 16)
                .toUtf8()
                .constData());
            }
            //LogInfo("------%0x------",baseAddress);
        //}

        if(init_once == 0){
            init_once = 1;
        } else {
            fullAddress = startOffsetAddress+address;
        }
       
        //memoryMap[fullAddress-startAddress] = data;
        #if 0
        LogInfo(
            QStringLiteral("地址[%1]里面的完整内容是[%2]")
                .arg(fullAddress, 0, 16)
                .arg(line)
                .toUtf8()
                .constData()
            );
        #endif 

        #if 1

        if(startOffsetAddress == 0){

            if(fullAddress > programSize+startAddress){
                int remaining = fullAddress - ( programSize+startAddress);
                QByteArray padding(remaining, 0xFF);  // 填充数据
                memoryMap[programSize+remaining] = data;
                 programSize += remaining;
                emit SignallogLineEditMessage(QStringLiteral("填充[%1]字节0xFF在地址[%2]")
                                                  .arg(remaining)
                                                  .arg(address-remaining, 0, 16)
                                                  .toUtf8().constData());

            }
        } else {


        }


        memoryMap[programSize] = data;
        QByteArray data3 = memoryMap.value(programSize);


  
        emit SignallogLineEditMessage(     QStringLiteral("地址[%1]里面的数据内容是[%2]")
        .arg(programSize+startAddress, 0, 16)
        .arg(QString(data3.toHex()))
        .toUtf8()
        .constData());
        #endif 

        

        programSize += byteCount;
        break;
    }
    case 0x01: // 文件结束记录
        LogInfo(QStringLiteral("升级文件有效数据长度[%1]").arg(programSize, 0, 10).toUtf8().constData());

        emit SignallogLineEditMessage( QStringLiteral("升级文件有效数据长度[%1]").arg(programSize, 0, 10).toUtf8().constData()  );
        // 补全不足128字节的部分
        if (!memoryMap.isEmpty()) {
            // 1. 找到最大的实际数据地址（排除 0xFFFFFFFF）
            quint32 lastDataAddress = 0;
            for (auto it = memoryMap.constBegin(); it != memoryMap.constEnd(); ++it) {
                //if (it.key() != 0xFFFFFFFF && it.key() > lastDataAddress) {
                if(it.key() > lastDataAddress) {
                    lastDataAddress = it.key();
                }
            }

            // 2. 获取最后一个数据块
            if (memoryMap.contains(lastDataAddress)) {
                QByteArray lastData = memoryMap.value(lastDataAddress);
                int lastDataSize = lastData.size();
                //lastDataAddress += startAddress;
                LogInfo(QStringLiteral("内存最后地址[%1]大小是[%2]").arg(lastDataAddress, 0, 16).arg(lastDataSize, 0, 10).toUtf8().constData());
                emit SignallogLineEditMessage(QStringLiteral("固件内存最后偏移地址[%1]大小是[%2]").arg(lastDataAddress+startAddress, 0, 16).arg(lastDataSize, 0, 10).toUtf8().constData());
                // 3. 计算需要填充的字节数
                fillstartAddress = lastDataAddress;
                filloffsetAddress = fillstartAddress;
                int remaining = 128 - (programSize % 128);
                if (remaining != 128) {  // 如果不是128的整数倍，才填充
                    QByteArray padding(remaining, 0xFF);  // 填充数据
                    memoryMap[lastDataAddress + lastDataSize] = padding;  // 在最后地址后添加填充数据
                    filloffsetAddress = fillstartAddress+lastDataSize;
                    #if 0
                    LogInfo(QStringLiteral("填充%1字节0xFF在地址[%2]")
                                .arg(remaining)
                                .arg(lastDataAddress + lastDataSize, 0, 16)
                                .toUtf8().constData());
                    #endif 

                    emit SignallogLineEditMessage(QStringLiteral("填充%1字节0xFF在地址[%2]")
                    .arg(remaining)
                    .arg(lastDataAddress + lastDataSize, 0, 16)
                    .toUtf8().constData());
                    programSize += remaining;  // 更新总大小
                    LogInfo(QStringLiteral("填充FF后升级文件有效数据长度[%1]").arg(programSize, 0, 10).toUtf8().constData());
                    emit SignallogLineEditMessage(QStringLiteral("填充FF后升级文件有效数据长度为[%1]").arg(programSize, 0, 10).toUtf8().constData());
                }
            }


        }


       //memhexdata = getmemoryMapData(1);
       //hexstr = QString("%1").arg((quint8)memhexdata.at(0), 2, 16, QChar('0')).toUpper();

# if 1
        //for( block = 1; block<= programSize/128; block++){
            //block = programSize/128;
           // memhexdata = getmemoryMapData(block);

            for (int i = 0; i < memhexdata.size(); ++i) {
                // 转换为两位十六进制，不足补零
                 //hexstr = QString("%1").arg((quint8)memhexdata.at(i), 2, 16, QChar('0')).toUpper();
                 //LogInfo(QStringLiteral("第[%1]块内容是[%2]").arg(block, 0, 10).arg(hexstr, 0, 16).toUtf8().constData());
                // 每16字节换行
                if ((i + 1) % 16 == 0) {
                   // LogInfo("--------------------------------") ;
                }
            }

        //}

#endif

            checksumtotalfile = calculateChecksum(memoryMap,0,programSize-1);
            //LogInfo(tr("检验和内容是[%1]").arg(checksumtotalfile, 0, 10).toUtf8().constData());
            emit SignallogLineEditMessage(QStringLiteral("固件升级内容校验和是[%1]").arg(checksumtotalfile, 0, 10).toUtf8().constData());
            //otaprocess:: GetInstance()->set_process_step(0);

            //emit parserhexfinsh();


            emit SignallogLineEditMessage(   QStringLiteral("升级文件起始地址是[%1]")
                                              .arg(startAddress, 0, 16)
                                              .toUtf8()
                                              .constData());


        break;
    case 0x02: // 扩展段地址记录
    case 0x04: // 扩展线性地址记录
    {
        //memoryMap.clear();
        quint32 baseAddress = ((static_cast<quint8>(data.at(0)))<<8 | static_cast<quint8>(data.at(1)));
        if (recordType == 0x04) {
            baseAddress <<= 16;
        } else {
            baseAddress <<= 4;
        }
        startOffsetAddress = baseAddress;

        emit SignallogLineEditMessage(QStringLiteral("升级文件线性偏移地址是[%1]").arg(startOffsetAddress, 0, 16).toUtf8().constData());
        //LogInfo(QStringLiteral("扩展线性地址[%1]").arg(startOffsetAddress, 0, 16).toUtf8().constData());


        //memoryMap[0xFFFFFFFF] = QByteArray::number(baseAddress, 16);
        //QByteArray data1 = memoryMap.value(0xFFFFFFFF);
        //LogInfo("------%d------",static_cast<quint32>(data1.at(0)));

        //memoryMap[0xFFFFFFFF] = QByteArray(reinterpret_cast<const char*>(&baseAddress), sizeof(baseAddress));

        // 提取时反向转换
        //QByteArray data1 = memoryMap.value(0xFFFFFFFF);
        //quint32 value = *reinterpret_cast<const quint32*>(data1.constData());
        //LogInfo("------%0x------", value); // 正确打印 baseAddress 的值


        break;
    }
    default:
        //qWarning() << "Unsupported HEX record type:" << recordType;
        break;
    }

    return true;
}



bool HexFileParser::parseFile(const QString &filePath)
{
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qWarning() << "Failed to open hex file:" << filePath;
        return false;
    }

    memoryMap.clear();
    startAddress = 0xFFFFFFFF;
    endAddress = 0;
    programSize = 0;
    init_once = 0;
    startOffsetAddress = 0;
    startdataoffsetAddress = 0;

    QTextStream in(&file);
    while (!in.atEnd()) {
        QString line = in.readLine().trimmed();
        if (line.isEmpty() || !line.startsWith(':')) {
            continue;
        }

        if (!parseLine(line)) {
            file.close();
            return false;
        } else{

        }
    }

    file.close();
    return true;
}




QByteArray& HexFileParser:: getmemoryMapData(int block)
{
    static QByteArray result;
    result.clear();
    // Calculate address range based on block number
    quint32 startAddr = (block - 1) * 128;
    quint32 endAddr = block * 128 - 1;

    // Iterate through all keys in the memory map
    QMap<quint32, QByteArray>::const_iterator it;
    for (it = memoryMap.constBegin(); it != memoryMap.constEnd(); ++it) {
        quint32 addr = it.key();
        if (addr >= startAddr && addr <= endAddr) {
            result.append(it.value());
        }
    }

    return result;
}

// 重点：去掉 & 引用，去掉 static
QByteArray HexFileParser::getmemoryMapDataCopy(int block)
{
    QByteArray result;  // 局部变量，每次全新创建
    // Flash 空隙填 0xFF（勿用 resize 默认的 0x00，避免误写空数据导致 MCU 异常复位）
    result.fill(char(0xFF), 128);

    quint32 startAddr = (block - 1) * 128;
    quint32 endAddr = block * 128 - 1;

    QMap<quint32, QByteArray>::const_iterator it;
    for (it = memoryMap.constBegin(); it != memoryMap.constEnd(); ++it) {
        quint32 segAddr = it.key();
        const QByteArray& segData = it.value();
        quint32 segEndAddr = segAddr + segData.size() - 1;

        if (segEndAddr < startAddr || segAddr > endAddr)
            continue;

        quint32 overlapStart = qMax(segAddr, startAddr);
        quint32 overlapEnd = qMin(segEndAddr, endAddr);
        int segOffset = overlapStart - segAddr;
        int resultOffset = overlapStart - startAddr;
        int len = overlapEnd - overlapStart + 1;

        if (len > 0) {
            memcpy(result.data() + resultOffset, segData.constData() + segOffset, len);
        }
    }

    return result;  // 返回独立拷贝，绝对安全
}


quint32 HexFileParser::  calculateChecksum(const QMap<quint32, QByteArray>& memoryMap,quint32 startAddr,quint32 endAddr)
{
    quint32 checksum = 0;
    quint32 startAddr1 ;
    quint32 blockSize1;
    quint32 endAddr1;
    static int flag1 = 0;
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
            #if 0
            if(addr == 0){
                for (int i = 0; i < data.size(); ++i) {
                    // 转换为两位十六进制，不足补零
                    QString hexstr = QString("%1").arg((quint8)data.at(i), 2, 16, QChar('0')).toUpper();
                    LogInfo(QStringLiteral("地址[%1]里面内容是[%2]").arg(0, 0, 10).arg(hexstr, 0, 16).toUtf8().constData());
                    // 每16字节换行
                    if ((i + 1) % 16 == 0) {
                        LogInfo("--------------------------------") ;
                    }
                }

            }

            if(addr == fillstartAddress){
                for (int i = 0; i < data.size(); ++i) {
                    // 转换为两位十六进制，不足补零
                    QString hexstr = QString("%1").arg((quint8)data.at(i), 2, 16, QChar('0')).toUpper();
                    LogInfo(QStringLiteral("填充开始地址[%1]里面内容是[%2]").arg(fillstartAddress, 0, 16).arg(hexstr, 0, 16).toUtf8().constData());
                    // 每16字节换行
                    if ((i + 1) % 16 == 0) {
                        LogInfo("--------------------------------") ;
                    }
                }
                 //break;
            }

            if(addr == filloffsetAddress){
                for (int i = 0; i < data.size(); ++i) {
                    // 转换为两位十六进制，不足补零
                    QString hexstr = QString("%1").arg((quint8)data.at(i), 2, 16, QChar('0')).toUpper();
                    LogInfo(QStringLiteral("填充偏移地址[%1]里面内容是[%2]").arg(filloffsetAddress, 0, 16).arg(hexstr, 0, 16).toUtf8().constData());
                    // 每16字节换行
                    if ((i + 1) % 16 == 0) {
                        LogInfo("--------------------------------") ;
                    }
                }
                //break;
            }
            #endif

        }
            if(flag1==0){
                startAddr1 = it.key();
                flag1 = 1;
            }

             blockSize1 = programSize;
             endAddr1 = startAddr1 + blockSize1 - 1;

     
    }

    //LogInfo(QStringLiteral("内存块起始地址是[%1]总大小是[%2]结束地址是[%3]").arg(startAddr1, 0, 10).arg(blockSize1, 0, 10).arg(endAddr1, 0, 10).toUtf8().constData());

    return checksum;
}




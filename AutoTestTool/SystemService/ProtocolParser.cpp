#include "SystemService/ProtocolParser.h"
#include "SystemService/logutil.h"
#include "mainwindow.h"


ProtocolParser::ProtocolParser(QObject *parent)
    : QThread(parent),m_running(false),
     m_state(STATE_HEADER1)
{

}


ProtocolParser::~ProtocolParser()
{
    stopParser();
}


void ProtocolParser::startParser()
{
    if(!isRunning()) {
        m_running = true;
        start();
    }
}


void ProtocolParser::stopParser()
{
    m_running = false;
    if(!wait(1000)) {
        terminate();
        wait();
    }
}

void ProtocolParser::SlotRecvBytearr(const QByteArray& data)
{
    m_RecvByteArray.append(data);

    for (int i = 0; i < m_RecvByteArray.size(); ++i) {
        quint8 srcAddr = static_cast<quint8>(m_RecvByteArray.at(i));
        //LogInfo("%0x",srcAddr);
    }

}




void ProtocolParser::sendPacket(quint8 srcAddr, quint8 destAddr, quint8 cmd, const QByteArray &data)
{
    if(data.size() > 248) { // 协议限制：255-7(header+len+addr+cmd+crc)
        emit errorOccurred("Data too long");
        return;
    }

    QByteArray packet;
    packet.append(0xA5);  // 帧头1
    packet.append(0x5A);  // 帧头2
    packet.append(static_cast<char>(5 + data.size())); // 长度
    packet.append(static_cast<char>(srcAddr));
    packet.append(static_cast<char>(destAddr));
    packet.append(static_cast<char>(cmd));
    packet.append(data);

    quint16 crc = calculateCrc(packet.mid(3)); // 从源地址开始计算
    packet.append(static_cast<char>(crc & 0xFF));
    packet.append(static_cast<char>(crc >> 8));

    QMutexLocker locker(&m_mutex);

    m_sendByteArray.append(packet);
    //m_sendQueue.enqueue(packet);
}


QByteArray& ProtocolParser::PacketParserData(quint8 srcAddr, quint8 destAddr, quint8 cmd, const QByteArray &data)
{
    if(data.size() > 248) { // 协议限制：255-7(header+len+addr+cmd+crc)
        emit errorOccurred("Data too long");
    }

  //  QByteArray packet;
    packet.clear();
    packet.append(0xA5);  // 帧头1
    packet.append(0x5A);  // 帧头2
    packet.append(static_cast<quint8>(3+data.size())); // 长度
    packet.append(static_cast<quint8>(srcAddr));
    packet.append(static_cast<quint8>(destAddr));
    packet.append(static_cast<quint8>(cmd));
    packet.append(data);

    quint16 crc = calculateCrc(packet.mid(3)); // 从源地址开始计算
    packet.append(static_cast<quint8>(crc >> 8));
    packet.append(static_cast<quint8>(crc & 0xFF));

    //LogInfo("pack crch %0x crcl %x",((crc>>8) & 0xFF),(crc & 0xFF));

    return packet;


}




quint16 ProtocolParser::calculateCrc(const QByteArray &data)
{
    quint16 crc = 0xFFFF;
    for(int i = 0; i < data.size(); ++i) {
        crc ^= static_cast<quint8>(data.at(i));
        for(int j = 0; j < 8; ++j) {
            if(crc & 0x0001) {
                crc >>= 1;
                crc ^= 0xA001;
            } else {
                crc >>= 1;
            }
        }
    }
    return crc;
}


void ProtocolParser::processPacket()
{
    // 基本长度检查
    if(m_buffer.size() < 7) {
        emit errorOccurred("Invalid packet length");
        return;
    }

    // CRC校验
    int dataLength = static_cast<quint8>(m_buffer.at(2)) - 3; // 减去src+dest+cmd
    QByteArray crcData = m_buffer.mid(3, 3 + dataLength); // 从源地址开始
    quint16 receivedCrc = (static_cast<quint8>(m_buffer.at(m_buffer.size()-1)) << 8) |
                          static_cast<quint8>(m_buffer.at(m_buffer.size()-2));

    if(calculateCrc(crcData) != receivedCrc) {
        emit errorOccurred("CRC mismatch");
        return;
    }

    // 提取数据
    quint8 srcAddr = static_cast<quint8>(m_buffer.at(3));
    quint8 destAddr = static_cast<quint8>(m_buffer.at(4));
    quint8 cmd = static_cast<quint8>(m_buffer.at(5));
    QByteArray payload = m_buffer.mid(6, dataLength - 3); // 减去src+dest+cmd

    emit packetReceived(srcAddr, destAddr, cmd, payload);
}


bool ProtocolParser::writeToPort(const QByteArray &data)
{

    return true;
}

ProtocolParser*  ProtocolParser::GetInstance()
{
    static ProtocolParser* ins = nullptr;
    if(ins == nullptr){
        ins = new ProtocolParser;
    }
    return ins;
}


void ProtocolParser::run()
{
    m_state = STATE_HEADER1;
    m_buffer.clear();
    static int bytecnt = 0;
    quint8 headh,headl,datalen,crch,crcl;
    QByteArray tempbytearr;
    while(m_running) {
        msleep(10);
        bool Loop = true;
        //LogInfo("ProtocolParser run ");
        while(Loop){
            int len  = m_RecvByteArray.size();
            /*2BYTE帧头+1字节长度+1字节源地址+1字节目的地址+1字节命令码+N字节有效载荷+2字节CRC校验*/
            if(len >=7 ){
             headh = static_cast<quint8>(m_RecvByteArray.at(bytecnt));
             headl = static_cast<quint8>(m_RecvByteArray.at(bytecnt+1));
                if(headh == 0xa5 && headl == 0x5a){
                    datalen = static_cast<quint8>(m_RecvByteArray.at(bytecnt+2))+2+2+1;;/*2个字节帧头+2个字节CRC+1长度*/
                    if(len >= datalen){
                        /*判断CRC码*/
                        tempbytearr.clear();
                        tempbytearr = m_RecvByteArray.mid(bytecnt+3,static_cast<quint8>(m_RecvByteArray.at(bytecnt+2)));
                        quint16 crc = calculateCrc(tempbytearr);
                        crch = static_cast<quint8> (m_RecvByteArray.at(bytecnt+datalen-2));
                        crcl = static_cast<quint8> (m_RecvByteArray.at(bytecnt+datalen-1));
                        //LogInfo("cal crch %x crcl %x recv crch %x crcl %x framlen %d",(crc>>8)&0xff,(crc)&0xff,crch,crcl,datalen);
                        if((((crc>>8)&0xff) == crch) && ((crc &0xff) == crcl)){
                            //LogInfo("CRC CHECK SUCESS");

                            // 提取数据
                            quint8 srcAddr = static_cast<quint8>(m_RecvByteArray.at(bytecnt+3));
                            quint8 destAddr = static_cast<quint8>(m_RecvByteArray.at(bytecnt+4));
                            quint8 cmd = static_cast<quint8>(m_RecvByteArray.at(bytecnt+5));
                            QByteArray payload = m_RecvByteArray.mid(bytecnt+6, m_RecvByteArray.at(bytecnt+2) - 3); // 减去src+dest+cmd

                            if(cmd == 0xF0){
                                quint8 res1 = static_cast<quint8>(payload.at(0));
                                emit  SignallogLineEditMessage(
                                    QStringLiteral("原始数据-升级握手结果是[%1]")
                                        .arg(res1, 0, 10)
                                        .toUtf8()
                                        .constData()
                                    );
                            } else if(cmd == 0xF1){
                                quint8 res2 = static_cast<quint8>(payload.at(0));
                                emit  SignallogLineEditMessage(
                                    QStringLiteral("原始数据-app跳boot结果是[%1]")
                                        .arg(res2, 0, 10)
                                        .toUtf8()
                                        .constData()
                                    );


                            }else if(cmd == 0xF2){
                                quint8 data0 = static_cast<quint8>(payload.at(0));
                                quint8 data1 = static_cast<quint8>(payload.at(1));
                                quint8 data2 = static_cast<quint8>(payload.at(2));
                                quint8 data3 = static_cast<quint8>(payload.at(3));

                                quint32 seed = data0<<24 | data1<<16 | data2<<8 | data3;

                                emit  SignallogLineEditMessage(
                                    QStringLiteral("原始数据-索要的种子是[%1]")
                                        .arg(seed, 0, 16)
                                        .toUtf8()
                                        .constData()
                                    );


                            }else if(cmd == 0xF3){
                                quint8 res3 = static_cast<quint8>(payload.at(0));


                                emit  SignallogLineEditMessage(
                                    QStringLiteral("原始数据-密钥计算结果是[%1]")
                                        .arg(res3, 0, 16)
                                        .toUtf8()
                                        .constData()
                                    );

                            }


                            emit packetReceived(srcAddr, destAddr, cmd, payload);

                            m_RecvByteArray.remove(bytecnt,datalen);
                        } else {
                           // LogInfo("CRC CHECK ERROR ");

                            m_RecvByteArray.remove(bytecnt,datalen);
                        }


                    } else {
                        bytecnt = 0;
                        m_RecvByteArray.clear();
                       // LogInfo("Implete  one Frame");
                    }

                } else {
                    /*移除第一个字节*/
                    bytecnt++;
                    m_RecvByteArray = m_RecvByteArray.mid(1);
                   // LogInfo("head error");
                }

            } else {
                if(len > 0){ 
                    m_RecvByteArray.clear();
                    //LogInfo("Implete min one Frame");
                }
                bytecnt = 0;
                Loop = false;
            }
        }
    }
}













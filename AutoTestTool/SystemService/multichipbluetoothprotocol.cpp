#include "multichipbluetoothprotocol.h"

#include "SystemService/logutil.h"

#include <QByteArray>
#include <QTextCodec>
#include <QtGlobal>
#include <cstdint>


static const uint16_t CRC16_TABLE[] = {
    0x0000, 0xC0C1, 0xC181, 0x0140, 0xC301, 0x03C0, 0x0280, 0xC241,
    0xC601, 0x06C0, 0x0780, 0xC741, 0x0500, 0xC5C1, 0xC481, 0x0440,
    0xCC01, 0x0CC0, 0x0D80, 0xCD41, 0x0F00, 0xCFC1, 0xCE81, 0x0E40,
    0x0A00, 0xCAC1, 0xCB81, 0x0B40, 0xC901, 0x09C0, 0x0880, 0xC841,
    0xD801, 0x18C0, 0x1980, 0xD941, 0x1B00, 0xDBC1, 0xDA81, 0x1A40,
    0x1E00, 0xDEC1, 0xDF81, 0x1F40, 0xDD01, 0x1DC0, 0x1C80, 0xDC41,
    0x1400, 0xD4C1, 0xD581, 0x1540, 0xD701, 0x17C0, 0x1680, 0xD641,
    0xD201, 0x12C0, 0x1380, 0xD341, 0x1100, 0xD1C1, 0xD081, 0x1040,
    0xF001, 0x30C0, 0x3180, 0xF141, 0x3300, 0xF3C1, 0xF281, 0x3240,
    0x3600, 0xF6C1, 0xF781, 0x3740, 0xF501, 0x35C0, 0x3480, 0xF441,
    0x3C00, 0xFCC1, 0xFD81, 0x3D40, 0xFF01, 0x3FC0, 0x3E80, 0xFE41,
    0xFA01, 0x3AC0, 0x3B80, 0xFB41, 0x3900, 0xF9C1, 0xF881, 0x3840,
    0x2800, 0xE8C1, 0xE981, 0x2940, 0xEB01, 0x2BC0, 0x2A80, 0xEA41,
    0xEE01, 0x2EC0, 0x2F80, 0xEF41, 0x2D00, 0xEDC1, 0xEC81, 0x2C40,
    0xE401, 0x24C0, 0x2580, 0xE541, 0x2700, 0xE7C1, 0xE681, 0x2640,
    0x2200, 0xE2C1, 0xE381, 0x2340, 0xE101, 0x21C0, 0x2080, 0xE041,
    0xA001, 0x60C0, 0x6180, 0xA141, 0x6300, 0xA3C1, 0xA281, 0x6240,
    0x6600, 0xA6C1, 0xA781, 0x6740, 0xA501, 0x65C0, 0x6480, 0xA441,
    0x6C00, 0xACC1, 0xAD81, 0x6D40, 0xAF01, 0x6FC0, 0x6E80, 0xAE41,
    0xAA01, 0x6AC0, 0x6B80, 0xAB41, 0x6900, 0xA9C1, 0xA881, 0x6840,
    0x7800, 0xB8C1, 0xB981, 0x7940, 0xBB01, 0x7BC0, 0x7A80, 0xBA41,
    0xBE01, 0x7EC0, 0x7F80, 0xBF41, 0x7D00, 0xBDC1, 0xBC81, 0x7C40,
    0xB401, 0x74C0, 0x7580, 0xB541, 0x7700, 0xB7C1, 0xB681, 0x7640,
    0x7200, 0xB2C1, 0xB381, 0x7340, 0xB101, 0x71C0, 0x7080, 0xB041,
    0x5000, 0x90C1, 0x9181, 0x5140, 0x9301, 0x53C0, 0x5280, 0x9241,
    0x9601, 0x56C0, 0x5780, 0x9741, 0x5500, 0x95C1, 0x9481, 0x5440,
    0x9C01, 0x5CC0, 0x5D80, 0x9D41, 0x5F00, 0x9FC1, 0x9E81, 0x5E40,
    0x5A00, 0x9AC1, 0x9B81, 0x5B40, 0x9901, 0x59C0, 0x5880, 0x9841,
    0x8801, 0x48C0, 0x4980, 0x8941, 0x4B00, 0x8BC1, 0x8A81, 0x4A40,
    0x4E00, 0x8EC1, 0x8F81, 0x4F40, 0x8D01, 0x4DC0, 0x4C80, 0x8C41,
    0x4400, 0x84C1, 0x8581, 0x4540, 0x8701, 0x47C0, 0x4680, 0x8641,
    0x8201, 0x42C0, 0x4380, 0x8341, 0x4100, 0x81C1, 0x8081, 0x4040
};


/*校验函数*/
uint16_t crcCheckData(const uint8_t *puchMsg, uint16_t usDataLen) {
    uint16_t wCRC = 0xFFFF;  // 初始值

    for (uint16_t i = 0; i < usDataLen; i++) {
        wCRC = (wCRC >> 8) ^ CRC16_TABLE[(wCRC ^ puchMsg[i]) & 0xFF];
    }

    return wCRC;
}

namespace AutoTestMaster {

    const char BlueTooth_Multi_Chip_Head[3] = {char(0xBB), char(0xCC), char(0)};

    /*协议解析*/
    void HandleData(QByteArray &m_buffByteArray, QList<QByteArray> &analysisDataList)
    {

        while (m_buffByteArray.size() >= 2 + 1 + 1 +1 + 2) { /*2字节帧头+1字节长度+1字节命令+2字节校验*/

            // 查找数据包头部
            int headerIndex = m_buffByteArray.indexOf(QByteArray(BlueTooth_Multi_Chip_Head));

            if (headerIndex < 0) {
                // 继续等处理处理
                //LogInfo("frame head error");
                //m_buffByteArray.clear();
                //m_buffByteArray = m_buffByteArray.mid(2);
                break;
            }

            int packetLength = m_buffByteArray[2] + 5; // 包长度（包括2字节包头+1字节长度+2字节校验）

            // 确保有完整的数据包
            if (m_buffByteArray.size() < packetLength) {
                LogInfo("frame len not enough");
                break;
            }


            // 提取完整数据包
            QByteArray packet = m_buffByteArray.mid(headerIndex, packetLength);
            // 从缓冲区移除已处理的数据
            m_buffByteArray = m_buffByteArray.mid(packetLength);

            // 校验一下
            //BB CC 02 00 00 FF FF
            uint iLength = packet[2];
            uint8_t *Bytes = (uint8_t *)packet.data();
            uint16_t uCRC = ((uint8_t)Bytes[3 + iLength]) * 256 + ((uint8_t)Bytes[4 + iLength]);
            uint16_t uCorrect = crcCheckData((uint8_t *)(Bytes + 3), iLength);
            //LogInfo("len:%d,uCorrect:%d,uCRC:%d，packetLength:%d,headerIndex:%d",iLength,uCorrect,uCRC,packetLength,headerIndex);
            if (uCRC != uCorrect) {
                LogInfo("CRC error");
                continue;
            }

            // 添加到结果列表
            analysisDataList.append(packet);

        }


    }

    /*数据打包*/
    void packageData(QByteArray &data, AutoTestMasterCmd cmd, const QByteArray &payload) {
        // 构建CRC校验数据
        QByteArray crcData;
        crcData.append((unsigned char)cmd);
        if (!payload.isEmpty()) {
            crcData.append(payload);
        }
        // 计算CRC校验码
        uint16_t crc = crcCheckData((uint8_t*)(crcData.constData()), crcData.length());

        // 清空数据缓冲区
        data.clear();

        // 包头
        data.append(BlueTooth_Multi_Chip_Head);

        // 计算有效载荷长度（不包括包头和长度字段本身）
        int payloadLen = crcData.length();
        data.append((unsigned char)(payloadLen % 256));

        // 命令位
        data.append((unsigned char)cmd);

        if (!payload.isEmpty()) {
        // 数据载荷
            data.append(payload);
        }
        // 添加CRC校验码（高字节在前，低字节在后）
        data.append((unsigned char) (crc >> 8));  // 高字节
        data.append((unsigned char) (crc & 0xFF)); // 低字节
    }
}


/*L3相关协议解析*/
namespace MDProductL3 {

    const char BlueTooth_Multi_Chip_Head_L3[3] = {char(0xA5), char(0x5A), char(0)};
    void packageData(QByteArray &data, MultiChipTargetAddress src, MultiChipTargetAddress dst,
                     MDProductL3Cmd cmd, const QByteArray &payload) {
        // 构建CRC校验数据
        QByteArray crcData;
        crcData.append((unsigned char)src);
        crcData.append((unsigned char)dst);
        crcData.append((unsigned char)cmd);
        if (!payload.isEmpty()) {
            crcData.append(payload);
        }
        // 计算CRC校验码
        uint16_t crc = crcCheckData((uint8_t*)(crcData.constData()), crcData.length());

        // 清空数据缓冲区
        data.clear();

        // 包头
        data.append(BlueTooth_Multi_Chip_Head_L3);

        // 计算有效载荷长度（不包括包头和长度字段本身）
        int payloadLen = crcData.length();
        // 有效长度
        data.append((unsigned char)(payloadLen % 256));

        // 源地址
        data.append((unsigned char)src);

        // 目标地址
        data.append((unsigned char)dst);

        // 命令位
        data.append((unsigned char)cmd);

        if (!payload.isEmpty()) {
            // 数据载荷
            data.append(payload);
        }

        // 添加CRC校验码（高字节在前，低字节在后）
        data.append((unsigned char) (crc >> 8));  // 高字节
        data.append((unsigned char) (crc & 0xFF)); // 低字节
    }

    void handleData(QByteArray &buffByteArray, QList<QByteArray> &analysisDataList) {
        const int headerLength = 2; // 头部长度（0xA5, 0x5A）
        while (buffByteArray.size() >= headerLength + 1 + 1 + 1 + 1 + 1 + 2) { // 至少需要头部+长度字节+源地址+目标地址+命令+荷载至少1位+2位校验
            // 查找数据包头部
            int headerIndex = buffByteArray.indexOf(QByteArray(BlueTooth_Multi_Chip_Head_L3));

            if (headerIndex < 0) {
                // 继续等处理处理
                // 没有找到有效包头，清空缓冲区
                LogError("not L30 FrameHead");
                buffByteArray.clear();
                break;
            }

            // 如果包头不在开头，移除前面的无效数据
            if (headerIndex > 0) {
                LogError("FrameHead not PosZero");
                buffByteArray = buffByteArray.mid(headerIndex);
                continue; // 重新处理
            }

            int packetLength = buffByteArray[2] + 5; // 包长度（包括包头+长度字节+源地址+目标地址+命令+荷载至少1位+2位校验）

            // 确保有完整的数据包
            if (buffByteArray.size() < packetLength) {
                LogError("FrameLen Not Enough");
                break;
            }

            // 提取完整数据包
            QByteArray packet = buffByteArray.mid(headerIndex, packetLength);
            // 从缓冲区移除已处理的数据
            buffByteArray = buffByteArray.mid(packetLength);

            // 校验一下
            uint iLength = packet[2];
            uint8_t *Bytes = (uint8_t *)packet.data();
            uint16_t uCRC = ((uint8_t)Bytes[3 + iLength]) * 256 + ((uint8_t)Bytes[4 + iLength]);
            uint16_t uCorrect = crcCheckData((uint8_t *)(Bytes + 3), iLength);

            if (uCRC != uCorrect) {
                continue;
            }
            // 添加到结果列表
            analysisDataList.append(packet);


        }
    }

}









namespace MDProductE1 {

const char BlueTooth_Multi_Chip_Head[3] = {char(0xAA), char(0xA5), char(0)};
const char BlueTooth_Multi_RESChip_Head[3] = {char(0xBB), char(0xA5), char(0)};
/*协议解析*/
void HandleData(QByteArray &m_buffByteArray, QList<QByteArray> &analysisDataList)
{

    while (m_buffByteArray.size() >= 2 + 1  +1 + 2) { /*2字节帧头+1字节长度+1字节命令+2字节校验*/

        // 查找数据包头部
        int headerIndex = m_buffByteArray.indexOf(QByteArray(BlueTooth_Multi_RESChip_Head));

        if (headerIndex < 0) {
            // 继续等处理处理
            //LogInfo("frame head error");
            //m_buffByteArray.clear();
            //m_buffByteArray = m_buffByteArray.mid(2);
            break;
        }

        int packetLength = m_buffByteArray[2] + 5; // 包长度（包括2字节包头+1字节长度+2字节校验）

        // 确保有完整的数据包
        if (m_buffByteArray.size() < packetLength) {
            LogInfo("frame len not enough");
            break;
        }


        // 提取完整数据包
        QByteArray packet = m_buffByteArray.mid(headerIndex, packetLength);
        // 从缓冲区移除已处理的数据
        m_buffByteArray = m_buffByteArray.mid(packetLength);

        // 校验一下
        //BB CC 02 00 00 FF FF
        uint iLength = packet[2];
        uint8_t *Bytes = (uint8_t *)packet.data();
        uint16_t uCRC = ((uint8_t)Bytes[3 + iLength]) * 256 + ((uint8_t)Bytes[4 + iLength]);
        uint16_t uCorrect = crcCheckData((uint8_t *)(Bytes + 3), iLength);
        //LogInfo("len:%d,uCorrect:%d,uCRC:%d，packetLength:%d,headerIndex:%d",iLength,uCorrect,uCRC,packetLength,headerIndex);
        if (uCRC != uCorrect) {
            LogInfo("CRC error");
            continue;
        }

        // 添加到结果列表
        analysisDataList.append(packet);

    }


}

/*数据打包*/
void packageData(QByteArray &data, MDProductE1Cmd cmd, const QByteArray &payload) {
    // 构建CRC校验数据
    QByteArray crcData;
    crcData.append((unsigned char)cmd);
    if (!payload.isEmpty()) {
        crcData.append(payload);
    }
    // 计算CRC校验码
    uint16_t crc = crcCheckData((uint8_t*)(crcData.constData()), crcData.length());

    // 清空数据缓冲区
    data.clear();

    // 包头
    data.append(BlueTooth_Multi_Chip_Head);

    // 计算有效载荷长度（不包括包头和长度字段本身）
    int payloadLen = crcData.length();
    data.append((unsigned char)(payloadLen % 256));

    // 命令位
    data.append((unsigned char)cmd);

    if (!payload.isEmpty()) {
        // 数据载荷
        data.append(payload);
    }
    // 添加CRC校验码（高字节在前，低字节在后）
    data.append((unsigned char) (crc >> 8));  // 高字节
    data.append((unsigned char) (crc & 0xFF)); // 低字节
}
}

namespace MDProductT30 {

const char BlueTooth_Multi_Chip_Head[3] = {char(0xAA), char(0xA5), char(0)};
const char BlueTooth_Multi_RESChip_Head[3] = {char(0xBB), char(0xA5), char(0)};

void HandleData(QByteArray &m_buffByteArray, QList<QByteArray> &analysisDataList)
{
    while (m_buffByteArray.size() >= 2 + 1 + 1 + 2) {
        int headerIndex = m_buffByteArray.indexOf(QByteArray(BlueTooth_Multi_RESChip_Head));
        if (headerIndex < 0) {
            break;
        }

        int packetLength = m_buffByteArray[2] + 5;
        if (m_buffByteArray.size() < packetLength) {
            LogInfo("frame len not enough");
            break;
        }

        QByteArray packet = m_buffByteArray.mid(headerIndex, packetLength);
        m_buffByteArray = m_buffByteArray.mid(packetLength);

        uint iLength = packet[2];
        uint8_t *Bytes = (uint8_t *)packet.data();
        uint16_t uCRC = ((uint8_t)Bytes[3 + iLength]) * 256 + ((uint8_t)Bytes[4 + iLength]);
        uint16_t uCorrect = crcCheckData((uint8_t *)(Bytes + 3), iLength);
        if (uCRC != uCorrect) {
            LogInfo("CRC error");
            continue;
        }

        analysisDataList.append(packet);
    }
}

void packageData(QByteArray &data, MDProductT30Cmd cmd, const QByteArray &payload)
{
    QByteArray crcData;
    crcData.append((unsigned char)cmd);
    if (!payload.isEmpty()) {
        crcData.append(payload);
    }
    uint16_t crc = crcCheckData((uint8_t *)(crcData.constData()), crcData.length());

    data.clear();
    data.append(BlueTooth_Multi_Chip_Head);
    int payloadLen = crcData.length();
    data.append((unsigned char)(payloadLen % 256));
    data.append((unsigned char)cmd);
    if (!payload.isEmpty()) {
        data.append(payload);
    }
    data.append((unsigned char)(crc >> 8));
    data.append((unsigned char)(crc & 0xFF));
}

}








/*******************************************************************************
|  File Name:  ${fileName}
|  Description:  ${description}
|-------------------------------------------------------------------------------
| (c) This software is the proprietary of MD.
|     All rights are reserved by MD.
|-------------------------------------------------------------------------------
| Initials      Name                   Company
| --------      --------------------   -----------------------------------------
| XYJ           XiaoYongJun            MD
|-------------------------------------------------------------------------------
|               R E V I S I O N   H I S T O R Y
|-------------------------------------------------------------------------------
| Date          Version      Author    Description
| ------------  --------     -------   ------------------------------------
| ${createTime}  01.00.00     XYJ       Creation
|
|******************************************************************************/
#ifndef _APP_TEMPLATE_H_
#define _APP_TEMPLATE_H_


/*******************************************************************************
|    Other Header File Inclusion
|******************************************************************************/
#include <stdint.h>
#ifdef __cplusplus
extern"C"{
#endif
/*******************************************************************************
|    Macro Definition 
|******************************************************************************/

/*******************************************************************************
|    Enum Definition 
|******************************************************************************/

/*******************************************************************************
|    Typedef Definition
|******************************************************************************/

/*******************************************************************************
|    Global Function Prototypes 
|******************************************************************************/






#ifdef __cplusplus
}
#endif



#endif

#ifndef EMGSIGNALPROCESSOR_H
#define EMGSIGNALPROCESSOR_H

#include <array>
#include <cstdint>

struct EmgProcessResult {
    uint16_t rmsUv = 0;
    uint16_t freqTenthHz = 0;
    bool valid = false;
};

class EmgSignalProcessor
{
public:
    static constexpr int kSampleBatchSize = 16;

    struct Config {
        float sampleFreq = 2048.0f;
        int relayTimeMs = 400;
        int vRef = 4095;
        int hardGain = 1125;
        bool subtractVRefFromRaw = true;
        bool applyNotchFilter = false;
    };

    EmgSignalProcessor();

    void setConfig(const Config &config);
    Config config() const;

    void init();
    void reset();
    void tick1Ms();
    void setCollecting(bool collecting);

    EmgProcessResult processBatch(const int16_t adcPoints[kSampleBatchSize]);
    uint16_t freqValue(uint8_t channel = 0) const;

private:
    int16_t convertAdcValue(int16_t rawAdc) const;
    uint16_t calcRms(uint8_t channel, int dataNum);

    Config m_config;
    bool m_collecting = false;
    uint16_t m_relayCnt = 0;

    float m_pelvicBuf[2][kSampleBatchSize];
    float m_lpfPelvicBuf[2][kSampleBatchSize];
    float m_lpfFreqBuf[2][kSampleBatchSize];

    float m_sampleBuf[2];
    float m_lpfSampleBuf[2];
    uint16_t m_sampleCnt[2];
    uint16_t m_lpfSampleCnt[2];
    uint16_t m_freqRms[2];
    uint16_t m_lpfFreqRms[2];

    uint16_t m_finishCnt[2];
    uint16_t m_startCnt[2];
    uint16_t m_totalCnt[2];
    uint16_t m_lpfFinishCnt[2];
    uint16_t m_lpfStartCnt[2];
    uint16_t m_lpfTotalCnt[2];
    uint16_t m_firstFlag[2];
    uint16_t m_lpfFirstFlag[2];
    uint8_t m_upFlag[2];
    uint8_t m_lpfUpFlag[2];

    uint16_t m_rmsUv[2];
};

#endif // EMGSIGNALPROCESSOR_H

#include "EmgSignalProcessor.h"

#include "StdEmgFilter.h"

#include <cmath>
#include <cstring>

namespace {
constexpr int kChannel1 = 0;
constexpr int kChannel2 = 1;
constexpr int kWindowSize = 2048;
}

EmgSignalProcessor::EmgSignalProcessor()
{
    init();
}

void EmgSignalProcessor::setConfig(const Config &config)
{
    m_config = config;
    init();
}

EmgSignalProcessor::Config EmgSignalProcessor::config() const
{
    return m_config;
}

void EmgSignalProcessor::init()
{
    reset();

    EmgFilter::lowFilterInit(EmgFilter::EMG_RMS_CH, m_config.sampleFreq, 800.0f);
    EmgFilter::highFilterInit(EmgFilter::EMG_RMS_CH, m_config.sampleFreq, 5.0f);
    EmgFilter::lowFilterInit(EmgFilter::EMG_FREQ_CH, m_config.sampleFreq, 80.0f);
    EmgFilter::highFilterInit(EmgFilter::EMG_FREQ_CH, m_config.sampleFreq, 5.0f);
}

void EmgSignalProcessor::reset()
{
    m_relayCnt = 0;
    m_collecting = false;

    std::memset(m_pelvicBuf, 0, sizeof(m_pelvicBuf));
    std::memset(m_lpfPelvicBuf, 0, sizeof(m_lpfPelvicBuf));
    std::memset(m_lpfFreqBuf, 0, sizeof(m_lpfFreqBuf));

    std::memset(m_sampleBuf, 0, sizeof(m_sampleBuf));
    std::memset(m_lpfSampleBuf, 0, sizeof(m_lpfSampleBuf));
    std::memset(m_sampleCnt, 0, sizeof(m_sampleCnt));
    std::memset(m_lpfSampleCnt, 0, sizeof(m_lpfSampleCnt));
    std::memset(m_freqRms, 0, sizeof(m_freqRms));
    std::memset(m_lpfFreqRms, 0, sizeof(m_lpfFreqRms));
    std::memset(m_finishCnt, 0, sizeof(m_finishCnt));
    std::memset(m_startCnt, 0, sizeof(m_startCnt));
    std::memset(m_totalCnt, 0, sizeof(m_totalCnt));
    std::memset(m_lpfFinishCnt, 0, sizeof(m_lpfFinishCnt));
    std::memset(m_lpfStartCnt, 0, sizeof(m_lpfStartCnt));
    std::memset(m_lpfTotalCnt, 0, sizeof(m_lpfTotalCnt));
    std::memset(m_firstFlag, 0, sizeof(m_firstFlag));
    std::memset(m_lpfFirstFlag, 0, sizeof(m_lpfFirstFlag));
    std::memset(m_upFlag, 0, sizeof(m_upFlag));
    std::memset(m_lpfUpFlag, 0, sizeof(m_lpfUpFlag));
    std::memset(m_rmsUv, 0, sizeof(m_rmsUv));
}

void EmgSignalProcessor::tick1Ms()
{
    if (!m_collecting) {
        return;
    }

    if (m_relayCnt < static_cast<uint16_t>(m_config.relayTimeMs)) {
        ++m_relayCnt;
    }
}

void EmgSignalProcessor::setCollecting(bool collecting)
{
    m_collecting = collecting;
    if (!collecting) {
        m_relayCnt = 0;
    }
}

int16_t EmgSignalProcessor::convertAdcValue(int16_t rawAdc) const
{
    if (m_config.subtractVRefFromRaw) {
        return static_cast<int16_t>(rawAdc - m_config.vRef);
    }
    return rawAdc;
}

uint16_t EmgSignalProcessor::calcRms(uint8_t channel, int dataNum)
{
    float tempPel = 0.0f;
    const int limitedValue = m_config.vRef;

    for (int index = 0; index < dataNum; ++index) {
        float hfValue = EmgFilter::highFilterCal(channel, m_lpfPelvicBuf[kChannel1][index]);

        if (hfValue > limitedValue) {
            hfValue = static_cast<float>(limitedValue);
        } else if (hfValue < -limitedValue) {
            hfValue = static_cast<float>(-limitedValue);
        }

        tempPel += std::pow(hfValue, 2.0f);
    }

    tempPel /= static_cast<float>(dataNum);
    tempPel = std::pow(tempPel, 0.5f);
    tempPel = tempPel * 1000/static_cast<float>(m_config.hardGain);

    return static_cast<uint16_t>(tempPel);
}

EmgProcessResult EmgSignalProcessor::processBatch(const int16_t adcPoints[kSampleBatchSize])
{
    EmgProcessResult result;

    # if 0
    float tempPel = 0.0f;

    /*肌电幅值计算*/
    for (int index = 0; index < kSampleBatchSize; ++index) {

        if (m_config.applyNotchFilter) {
            const float sampleValue = static_cast<float>(convertAdcValue(adcPoints[index]));
            m_pelvicBuf[kChannel1][index] = EmgFilter::iirNotchFilter(kChannel1, sampleValue);
        } else {
            m_pelvicBuf[kChannel1][index] = adcPoints[index];
        }

        /*幅值通道800HZ低通*/
        m_lpfPelvicBuf[kChannel1][index] = EmgFilter::lowFilterCal(EmgFilter::EMG_RMS_CH, m_pelvicBuf[kChannel1][index]);
        /*幅值通道5HZ高通*/
        const float hfMain = EmgFilter::highFilterCal(EmgFilter::EMG_RMS_CH, m_lpfPelvicBuf[kChannel1][index]);

        const int limitedValue = m_config.vRef;

        if (hfMain > limitedValue) {
            hfMain = static_cast<float>(limitedValue);
        } else if (hfMain < -limitedValue) {
            hfMain = static_cast<float>(-limitedValue);
        }

        tempPel += std::pow(hfMain, 2.0f);


    }

    tempPel /= static_cast<float>(dataNum);
    tempPel = std::pow(tempPel, 0.5f);
    tempPel = tempPel * 3000000.0f / 4095.0f / static_cast<float>(m_config.hardGain);

    #endif


    for (int index = 0; index < kSampleBatchSize; ++index) {

        if (m_config.applyNotchFilter) {
            const float sampleValue = static_cast<float>(convertAdcValue(adcPoints[index]));
            m_pelvicBuf[kChannel1][index] = EmgFilter::iirNotchFilter(kChannel1, sampleValue);
        } else {
            m_pelvicBuf[kChannel1][index] = adcPoints[index];
        }

        m_lpfPelvicBuf[kChannel1][index] = EmgFilter::lowFilterCal(
            EmgFilter::EMG_RMS_CH, m_pelvicBuf[kChannel1][index]);
        m_lpfFreqBuf[kChannel1][index] = EmgFilter::lowFilterCal(
            EmgFilter::EMG_FREQ_CH, m_pelvicBuf[kChannel1][index]);
        const float hfMain = EmgFilter::highFilterCal(
            EmgFilter::EMG_RMS_CH, m_lpfPelvicBuf[kChannel1][index]);
        const float hfForFreq = EmgFilter::highFilterCal(
            EmgFilter::EMG_FREQ_CH, m_lpfFreqBuf[kChannel1][index]);

        for (uint8_t chan = 0; chan < 1; ++chan) {
            if (m_relayCnt >= static_cast<uint16_t>(m_config.relayTimeMs)) {
                if (m_lpfSampleCnt[chan] < kWindowSize) {
                    ++m_lpfSampleCnt[chan];

                    if ((hfForFreq > 0.0001f) && (m_lpfSampleBuf[chan] < -0.0001f)) {
                        m_lpfUpFlag[chan] = 1;
                        if (m_lpfFirstFlag[chan] == 0) {
                            m_lpfTotalCnt[chan] = 0;
                            m_lpfStartCnt[chan] = m_lpfSampleCnt[chan];
                        }
                    } else if ((hfForFreq < -0.0001f) && (m_lpfSampleBuf[chan] > 0.0001f)) {
                        if (m_lpfUpFlag[chan] == 1) {
                            m_lpfUpFlag[chan] = 0;
                            m_lpfFinishCnt[chan] = m_lpfSampleCnt[chan];
                            ++m_lpfTotalCnt[chan];
                            m_lpfFirstFlag[chan] = 1;
                        }
                    }

                    m_lpfSampleBuf[chan] = hfForFreq;
                } else {
                    m_lpfFirstFlag[chan] = 0;
                    m_lpfUpFlag[chan] = 0;
                    m_lpfSampleCnt[chan] = 0;

                    if (m_lpfFinishCnt[chan] > m_lpfStartCnt[chan]) {
                        m_lpfFreqRms[chan] = static_cast<uint16_t>(
                            (kWindowSize / 2) * 10 * (m_lpfTotalCnt[chan] * 2 - 1)
                            / (m_lpfFinishCnt[chan] - m_lpfStartCnt[chan]));
                    }
                }
            } else {
                m_lpfSampleCnt[chan] = 0;
            }

            if (m_relayCnt >= static_cast<uint16_t>(m_config.relayTimeMs)) {
                if (m_sampleCnt[chan] < kWindowSize) {
                    ++m_sampleCnt[chan];

                    if ((hfMain > 0.0001f) && (m_sampleBuf[chan] < -0.0001f)) {
                        m_upFlag[chan] = 1;
                        if (m_firstFlag[chan] == 0) {
                            m_totalCnt[chan] = 0;
                            m_startCnt[chan] = m_sampleCnt[chan];
                        }
                    } else if ((hfMain < -0.0001f) && (m_sampleBuf[chan] > 0.0001f)) {
                        if (m_upFlag[chan] == 1) {
                            m_upFlag[chan] = 0;
                            m_finishCnt[chan] = m_sampleCnt[chan];
                            ++m_totalCnt[chan];
                            m_firstFlag[chan] = 1;
                        }
                    }

                    m_sampleBuf[chan] = hfMain;
                } else {
                    m_firstFlag[chan] = 0;
                    m_upFlag[chan] = 0;
                    m_sampleCnt[chan] = 0;

                    if (m_finishCnt[chan] > m_startCnt[chan]) {
                        m_freqRms[chan] = static_cast<uint16_t>(
                            (kWindowSize / 2) * 10 * (m_totalCnt[chan] * 2 - 1)
                            / (m_finishCnt[chan] - m_startCnt[chan]));
                    }

                    if (m_freqRms[kChannel1] < 2000) {
                        m_freqRms[kChannel1] = m_lpfFreqRms[kChannel1];
                    }
                }
            } else {
                m_sampleCnt[chan] = 0;
            }
        }
    }

    if (m_relayCnt >= static_cast<uint16_t>(m_config.relayTimeMs)) {
        m_rmsUv[kChannel1] = calcRms(kChannel1, kSampleBatchSize);
    } else {
        m_rmsUv[kChannel1] = 0;
    }

    result.rmsUv = m_rmsUv[kChannel1];
    result.freqTenthHz = m_freqRms[kChannel1];
    result.valid = true;
    return result;
}

uint16_t EmgSignalProcessor::freqValue(uint8_t channel) const
{
    if (channel >= 2) {
        return 0;
    }
    return m_freqRms[channel];
}

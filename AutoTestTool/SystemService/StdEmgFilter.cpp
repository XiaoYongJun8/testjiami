#include "StdEmgFilter.h"

#include <cmath>

namespace EmgFilter {

static float w0[NOTCH_CH_NUM][3] = {{0}};

static float HFA0[HF_CH_NUM], HFA1[HF_CH_NUM], HFA2[HF_CH_NUM], HFB1[HF_CH_NUM], HFB2[HF_CH_NUM];
static float HFBuf[HF_CH_NUM][8];

static float LFA0[LF_CH_NUM], LFA1[LF_CH_NUM], LFA2[LF_CH_NUM], LFA3[LF_CH_NUM];
static float LFB1[LF_CH_NUM], LFB2[LF_CH_NUM], LFB3[LF_CH_NUM];
static float LFBuf[LF_CH_NUM][8];

static const float IIR_50Notch_B[3] = {
    0.97822413144526665f,
    -1.9334748016752483f,
    0.97822413144526665f
};

static const float IIR_50Notch_A[3] = {
    1.0f,
    -1.9334748016752483f,
    0.95644826289053331f
};

float iirNotchFilter(uint8_t chan, float data)
{
    if (chan >= NOTCH_CH_NUM) {
        return data;
    }

    w0[chan][0] = IIR_50Notch_A[0] * data - IIR_50Notch_A[1] * w0[chan][1] - IIR_50Notch_A[2] * w0[chan][2];
    const float filterOutput = IIR_50Notch_B[0] * w0[chan][0]
                             + IIR_50Notch_B[1] * w0[chan][1]
                             + IIR_50Notch_B[2] * w0[chan][2];

    w0[chan][2] = w0[chan][1];
    w0[chan][1] = w0[chan][0];

    return filterOutput;
}

void highFilterInit(uint8_t chan, float sampleFq, float fq)
{
    if (chan >= HF_CH_NUM) {
        return;
    }

    float mHfParam = fq;
    if (fq >= sampleFq / 3.0f) {
        mHfParam = sampleFq / 3.0f;
    }

    const float wp = std::tan(mHfParam * 3.1415926f / sampleFq);
    const float fenmu = std::pow(wp, 2) + std::pow(2.0f, 0.5f) * wp + 1.0f;
    HFA0[chan] = 1.0f / fenmu;
    HFA1[chan] = -2.0f / fenmu;
    HFA2[chan] = 1.0f / fenmu;
    HFB1[chan] = (2.0f * std::pow(wp, 2) - 2.0f) / fenmu;
    HFB2[chan] = (std::pow(wp, 2) - std::pow(2.0f, 0.5f) * wp + 1.0f) / fenmu;

    for (int i = 0; i < HF_CH_NUM; ++i) {
        for (int j = 0; j < 8; ++j) {
            HFBuf[i][j] = 0.0f;
        }
    }
}

float highFilterCal(uint8_t chan, float data)
{
    if (chan >= HF_CH_NUM) {
        return data;
    }

    HFBuf[chan][2] = HFBuf[chan][1];
    HFBuf[chan][1] = HFBuf[chan][0];

    HFBuf[chan][5] = HFBuf[chan][4];
    HFBuf[chan][4] = HFBuf[chan][3];
    HFBuf[chan][3] = data;
    HFBuf[chan][0] = HFBuf[chan][3] * HFA0[chan] + HFBuf[chan][4] * HFA1[chan] + HFBuf[chan][5] * HFA2[chan]
                    - HFBuf[chan][1] * HFB1[chan] - HFBuf[chan][2] * HFB2[chan];

    return HFBuf[chan][0];
}

void lowFilterInit(uint8_t chan, float sampleFq, float fq)
{
    if (chan >= LF_CH_NUM) {
        return;
    }

    float mLfParam = fq;
    if (fq >= sampleFq / 3.0f) {
        mLfParam = sampleFq / 3.0f;
    }

    const float wp = std::tan(mLfParam * 3.1415926f / sampleFq);
    const float fenmu = std::pow(wp, 3) + 2.0f * std::pow(wp, 2) + 2.0f * wp + 1.0f;
    LFA0[chan] = std::pow(wp, 3) / fenmu;
    LFA1[chan] = 3.0f * std::pow(wp, 3) / fenmu;
    LFA2[chan] = 3.0f * std::pow(wp, 3) / fenmu;
    LFA3[chan] = std::pow(wp, 3) / fenmu;
    LFB1[chan] = (3.0f * std::pow(wp, 3) + 2.0f * std::pow(wp, 2) - 2.0f * wp - 3.0f) / fenmu;
    LFB2[chan] = (3.0f * std::pow(wp, 3) - 2.0f * std::pow(wp, 2) - 2.0f * wp + 3.0f) / fenmu;
    LFB3[chan] = (std::pow(wp, 3) - 2.0f * std::pow(wp, 2) + 2.0f * wp - 1.0f) / fenmu;

    for (int i = 0; i < LF_CH_NUM; ++i) {
        for (int j = 0; j < 8; ++j) {
            LFBuf[i][j] = 0.0f;
        }
    }
}

float lowFilterCal(uint8_t chan, float data)
{
    if (chan >= LF_CH_NUM) {
        return data;
    }

    LFBuf[chan][3] = LFBuf[chan][2];
    LFBuf[chan][2] = LFBuf[chan][1];
    LFBuf[chan][1] = LFBuf[chan][0];

    LFBuf[chan][7] = LFBuf[chan][6];
    LFBuf[chan][6] = LFBuf[chan][5];
    LFBuf[chan][5] = LFBuf[chan][4];
    LFBuf[chan][4] = data;
    LFBuf[chan][0] = LFBuf[chan][4] * LFA0[chan] + LFBuf[chan][5] * LFA1[chan]
                    + LFBuf[chan][6] * LFA2[chan] + LFBuf[chan][7] * LFA3[chan]
                    - LFBuf[chan][1] * LFB1[chan] - LFBuf[chan][2] * LFB2[chan] - LFBuf[chan][3] * LFB3[chan];

    return LFBuf[chan][0];
}

} // namespace EmgFilter

#ifndef STDEMGFILTER_H
#define STDEMGFILTER_H

#include <cstdint>

namespace EmgFilter {

constexpr int NOTCH_CH_NUM = 2;
constexpr int HF_CH_NUM = 4;
constexpr int LF_CH_NUM = 4;

constexpr int EMG_RMS_CH = 0;
constexpr int EMG_FREQ_CH = 1;

float iirNotchFilter(uint8_t chan, float data);
void highFilterInit(uint8_t chan, float sampleFq, float fq);
float highFilterCal(uint8_t chan, float data);
void lowFilterInit(uint8_t chan, float sampleFq, float fq);
float lowFilterCal(uint8_t chan, float data);

} // namespace EmgFilter

#endif // STDEMGFILTER_H

#ifndef _EXCEL_COMMON_H_
#define _EXCEL_COMMON_H_

#include <QString>
#include <QtMath>


namespace T20Template
{
    // t20盆底 生产模板 半成品sheet0/成品sheet1
    const QString TEMPLATE_T20_PELVIC_PRODUCT = "D:/TestData/template/T20盆底主机测试记录单.xlsx";
    // t20盆底 qc模板
    const QString TEMPLATE_T20_PELVIC_QC = "D:/TestData/template/T2盆底主机模板.xlsx";
    // t20腹部 生产模板 半成品sheet0/成品sheet1
    const QString TEMPLATE_T20_ABDOMEN_PRODUCT = "D:/TestData/template/T20腹部主机测试记录单.xlsx";
    // t20腹部 qc模板
    const QString TEMPLATE_T20_ABDOMEN_QC = "D:/TestData/template/T2腹部主机模板.xlsx";
}

namespace E10Template
{
    // E10 QC模板
    const QString TEMPLATE_E10_QC = "D:/TestData/template/E10成品测试(QC).xlsx";
    // E10 半成品模板
    const QString TEMPLATE_E10_Semifinished = "D:/TestData/template/E10生产测试.xlsx";
}

namespace H3Template
{
    // 生产模板 半成品sheet0/成品sheet1
    const QString TEMPLATE_H3_PELVIC_PRODUCT = "D:/TestData/template/H3主机测试记录单.xlsx";
    // qc模板
    const QString TEMPLATE_H3_PELVIC_QC = "D:/TestData/template/H3主机模板(QC).xlsx";
}

namespace HE2Template
{
    // 生产模板 半成品sheet0/成品sheet1
    const QString TEMPLATE_HE2_PELVIC_PRODUCT = "D:/TestData/template/HE2主机测试记录单.xlsx";
    // qc模板
    const QString TEMPLATE_HE2_PELVIC_QC = "D:/TestData/template/HE2主机模板(QC).xlsx";
}

namespace L3Template
{
    // E10 QC模板
    const QString TEMPLATE_L3_QC = "D:/TestData/template/L3成品测试(QC).xlsx";
    // E10 半成品模板
    const QString TEMPLATE_L3_Process = "D:/TestData/template/L3生产测试.xlsx";
}

namespace Excel
{
    enum ParamType
    {
        notch_filter,               // 工频陷波
        resolution,                 // 分辨率
        indication_accuracy,        // 示值准确度
        system_noise,               // 系统噪声
        feedback_accuracy,          // 反馈阈值准确度
        passband,                   // 通频带
        squarewave_stim_intensity,  // 方波刺激强度
        squarewave_stim_frequence,  // 方波刺激频率
        squarewave_stim_plusewidth, // 方波刺激脉宽
        squarewave_stim_period,     // 方波刺激周期
        appearence,                // 外观
        electric_leakage,          // 漏电流
        firmware,                  // 固件
        lantingT2Product,          // 生产手动录入
        encryption_chip_rw,        // 加密芯片读写
        CMRR,                      // 共模抑制比
        diff_input_impedance,      // 差模输入阻抗
        serial_write,              // 编号烧写
        mediumpower_squarewave_stim_intensity,  // 中频方波刺激强度
        mediumpower_squarewave_stim_frequence,  // 中频方波刺激频率
        mediumpower_squarewave_stim_plusewidth, // 中频方波刺激脉宽
        pressure_in,               // 气泵充气
        pressure_out,              // 泄气阀放气
        pressure_tight,            // 气路密封性测试
        different_loads,           // 不同负载
        factory_no,                // 序列号验证
    };

    /**
     * @brief 误差百分比计算
     *
     * @param standardVal 标准值
     * @param realVal 实际值
     * @return float 误差百分比
     */
    inline float calcErrorPCT(float standardVal, float realVal)
    {
        if (standardVal == 0) {
            return 100;
        }
        return (realVal - standardVal) / (standardVal) * 100;
    }

    /**
     * @brief QString 转 wchar_t *
     *
     * @param text QString字符串
     * @return const wchar_t* 返回值
     */
    inline const wchar_t *to_wchar_t_ptr(QString text)
    {
        return reinterpret_cast<const wchar_t *>(text.utf16());
    }

    /**
     * @brief 计算共模抑制比
     *
     * @param v_output
     * @return float
     */
    inline float calcCMRR(float v_output)
    {
        return (qLn(1000000 / v_output) / qLn(10)) * 20;
    }

    /**
     * @brief 计算查差模输入阻抗
     *
     * @param v1
     * @param v2
     * @return float
     */
    inline float calcDiffInputImpedance(float v1, float v2)
    {
        return (2 * 0.62 * v2) / (v1 - v2);
    }
}
#endif

#ifndef EXCELTEMPLATE_H
#define EXCELTEMPLATE_H
#include <QString>

struct Cell
{
    Cell(int row, int col);
    Cell(int sheetNum, int row, int col);
    int sheet;
    int startRow;
    int startCol;
};

struct ReportTemplate
{
    ReportTemplate(Cell data1, Cell data2, Cell data3, Cell data4, Cell data5, Cell data6, Cell data7,
                   Cell data8, Cell data9, Cell data10, Cell data11, Cell data12, Cell data13, Cell data14,
                   Cell data15, Cell data16, Cell data17, Cell data18, Cell data19, Cell data20, Cell data21, Cell data22,
                   Cell data23, int channel_count, QString filePath, Cell data24, Cell data25, Cell data26, Cell data27,
                   Cell data28, Cell data29, Cell data30, Cell data31, Cell data32, Cell data33, Cell data34, Cell data35 = Cell(-1, -1),
                   Cell data36 = Cell(-1, -1), Cell data37 = Cell(-1, -1), Cell data38 = Cell(-1, -1), Cell data39 = Cell(-1, -1),
                   Cell data40 = Cell(-1, -1), Cell data41 = Cell(-1, -1), Cell data42 = Cell(-1, -1), Cell data43 = Cell(-1, -1),
                   Cell data44 = Cell(-1, -1), Cell data45 = Cell(-1, -1), Cell data46 = Cell(-1, -1), Cell data47 = Cell(-1, -1),
                   Cell data48 = Cell(-1, -1));
    Cell m_system_noise_record;
    Cell m_limit_frequency_adjust_record;
    Cell m_limit_frequency_confirm_record;
    Cell m_resolution_record;
    Cell m_real_value_accuracy_record;
    Cell m_diff_mode_input_impedance_record;
    Cell Feedback_threshold_accuracy_record;
    Cell transmission_bands_record;
    Cell output_stim_record;
    Cell output_stim_frequency_record;
    Cell output_pulse_record;
    Cell myoelectricity_gather_record;
    Cell biostim_record;
    Cell suppress_noise_record;
    Cell measure_range_record;
    Cell test_device_record;
    Cell product_code1;
    Cell product_code2;
    Cell production_date_time;
    Cell test_date_time1;
    Cell test_date_time2;
    Cell user_name;
    Cell test_result;
    int m_channel_count;
    QString m_filePath; // 模板的地址
    Cell product_type1;
    Cell product_type2;
    Cell appearence;
    Cell electric_leakage_record;
    Cell updown_time;
    Cell square_output_stim_record;
    Cell square_output_stim_frequency_record;
    Cell square_output_pulse_record;
    Cell pressure_record;
    Cell CMRR;
    Cell stim_test_record;
    Cell bluetooth_connect;
    Cell adjust_channel_current;
    Cell lantingII;         // 澜渟II手动录入项
    Cell write_serial_num1; // 烧录序列号
    Cell write_serial_num2; // 烧录序列号
    Cell write_serial_num3; // 烧录序列号
    Cell write_serialNum;   // 烧录检测 手动录入项
    Cell LED_test;          // 开机LED检测 手动录入项
    Cell Battery_function;  // 电源功能 手动录入项
    Cell firm_version;      // 下位机版本号
    Cell soft_version;      // 上位机测试软件版本号
    Cell fall_off_test;     // 脱落测试
    Cell uniformity_test;   // 软件型号与工单一致性
    Cell battery_check;     // 电池实际电量
};

namespace ExcelTemplate
{

    extern ReportTemplate report_PelvicSurfaceAnalysisSystem;
    extern ReportTemplate report_BioStim_cart_MLD_4;
    extern ReportTemplate report_BioStim_cart_MLD_2;
    extern ReportTemplate report_BioStim_cart_RSD_4;
    extern ReportTemplate report_BioStim_cart_RSD_2;
    extern ReportTemplate report_BioStim_big_portable_4;
    extern ReportTemplate report_BioStim_big_portable_2;
    extern ReportTemplate report_PelvicTrain;
    extern ReportTemplate report_BioStim_small_portable_MLD_4;
    extern ReportTemplate report_BioStim_small_portable_MLD_2;
    extern ReportTemplate report_BioStim_small_portable_RSD_4;
    extern ReportTemplate report_BioStim_small_portable_RSD_2;
    extern ReportTemplate report_Postpartum_recovery_portable;

    extern ReportTemplate report_PelvicSurfaceAnalysisSystem_ParaUp;
    extern ReportTemplate report_BioStim_cart_MLD_4_ParaUp;
    extern ReportTemplate report_BioStim_cart_MLD_2_ParaUp;
    extern ReportTemplate report_BioStim_cart_RSD_4_ParaUp;
    extern ReportTemplate report_BioStim_cart_RSD_2_ParaUp;
    extern ReportTemplate report_BioStim_big_portable_4_ParaUp;
    extern ReportTemplate report_BioStim_big_portable_2_ParaUp;
    extern ReportTemplate report_PelvicTrain_ParaUp;

    extern ReportTemplate report_LanTingII;

    extern ReportTemplate report_LanTingIII_HA;
    extern ReportTemplate report_LanTingIII_HD;
    extern ReportTemplate report_LanTingIII_HA_noAirBag;
    extern ReportTemplate report_LanTingIII_HD_noAirBag;

    extern ReportTemplate report_LanTingIII_HA_Sheet2;
    extern ReportTemplate report_LanTingIII_HD_Sheet2;
    extern ReportTemplate report_LanTingIII_HA_Sheet2_noAirBag;
    extern ReportTemplate report_LanTingIII_HD_Sheet2_noAirBag;

    extern ReportTemplate report_LanTingIII_HA_Sheet3;
    extern ReportTemplate report_LanTingIII_HD_Sheet3;
    extern ReportTemplate report_LanTingIII_HA_Sheet3_noAirBag;
    extern ReportTemplate report_LanTingIII_HD_Sheet3_noAirBag;

    extern ReportTemplate report_Product_LanTingIII_HA;          // 半成品
    extern ReportTemplate report_Product_LanTingIII_Finished_HA; // 成品
    extern ReportTemplate report_Product_LanTingIII_HD;          // 半成品
    extern ReportTemplate report_Product_LanTingIII_Finished_HD; // 成品

    extern ReportTemplate report_LanTingI;                  // QC
    extern ReportTemplate report_Product_LanTingI;          // 半成品
    extern ReportTemplate report_Product_LanTingI_Finished; // 成品

    extern ReportTemplate report_LanTingT2;                    // QC
    extern ReportTemplate report_Product_LanTingT2;            // 半成品
    extern ReportTemplate report_Product_LanTingT2_Finished;   // 成品
    extern ReportTemplate report_FactoryNo_LanTingT2_Finished; // 出厂编号写入
}

#endif // EXCELTEMPLATE_H

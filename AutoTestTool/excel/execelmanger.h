#ifndef EXECELMANGER_H
#define EXECELMANGER_H


#include <QObject>
#include "exceltemplate.h"
#include <QAxObject>

#include "libxl/libxl.h"
// libxl key
static const wchar_t *LIBXL_NAME = L"libxl";
static const wchar_t *LIBXL_KEY = L"windows-28232b0208c4ee0369ba6e68abv6v5i3";


namespace Excel
{
    enum ExcelDataType
    {
        system_noise_record,
        limit_frequency_adjust_record,
        limit_frequency_confirm_record,
        resolution_record,
        real_value_accuracy_record,
        diff_mode_input_impedance_record,
        Feedback_threshold_accuracy_record,
        transmission_bands_record,
        output_stim_record,
        output_stim_frequency_record,
        output_pulse_record,
        myoelectricity_gather_record,
        biostim_record,
        rise_fall_time_record,
        treat_time_record,
        suppress_noise_record,
        CMRR_record,
        test_device_record,
        measure_range_record,
        appearence_record,
        electric_leakage_record,
        square_output_stim_record,
        square_output_stim_frequency_record,
        square_output_stim_period_record,
        square_output_pulse_record,
        pressure_record,
        stim_test_record,
        bluetooth_connect,
        adjust_channel_current,
        lantingII,
        write_serial_num,
        write_serialNum,
        LED_test,
        Battery_function,
        firm_version,
        battery_check,
        fall_off_test,
        uniformity_test,
        semifinished_code,
        product_type,
        mediumpower_square_output_stim_record,
        mediumpower_square_output_stim_frequency_record,
        mediumpower_square_output_pulse_record,
        pressure_in_record,
        pressure_out_record,
        pressure_tight_record,
        different_loads_record,
    };
}


class ExcelManager : public QObject
{
    Q_OBJECT
public:

    explicit ExcelManager(QObject *parent = 0);
    ~ExcelManager();
    bool createExcel();
    void closeExcel();
    bool updateData(Excel::ExcelDataType dataType, const QVariant &var /*, const int startRow, const int startCol*/);

    bool write(QAxObject *worksheet, int row, int col, QString var);

    bool save(const QString &savePath);
signals:
public slots:
    void excelException(int code, QString source, QString description, QString help);

protected:
    QAxObject *m_excel;
    QAxObject *m_workbooks;
    QAxObject *m_workbook;
    QAxObject *m_worksheet1;
    QAxObject *m_worksheet2;
    ReportTemplate *m_excelTemplate;
    bool bexcelOpen;
    QAxObject *m_worksheet3;
};



#endif // EXECELMANGER_H

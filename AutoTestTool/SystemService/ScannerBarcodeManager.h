#ifndef SCANNERBARCODEMANAGER_H
#define SCANNERBARCODEMANAGER_H

#include <QDialog>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QButtonGroup>
#include <QFrame>
#include <QComboBox>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QDebug>
#include <QTimer>
#include <QDate>
#include <QSettings>
#include <QKeyEvent>
#include <QRegExp>
#include <QRegularExpression>

class ScannerBarcodeManager : public QDialog
{
    Q_OBJECT
public:


    // 扫码结果结构体
    struct ScanResult {
        bool isValid;           // 是否有效
        QString rawCode;        // 原始条码
        QString prefix;         // 前缀 M/m
        QString model;          // 型号 L310等
        QString year;           // 年份 2023
        QString monthWeek;      // 月/周 12
        QString serial;         // 序列号 12345
        QString suffix;         // 后缀 D/d
        QDateTime scanTime;     // 扫码时间

        ScanResult() : isValid(false) {}
    };
     ScannerBarcodeManager(const QString &strType, QWidget *parent = 0);

    void initUI();
     void start();
    void processBuffer();

    ScanResult  parseBarcode(const QString &barcode);

    void setBufferTimeout(int ms);
    void setPattern(const QString &pattern);
    void setdetailPattern(const QString &pattern);

 protected:
     virtual void keyPressEvent(QKeyEvent *event) Q_DECL_OVERRIDE;


private:
    QString m_strLantingType;
    QString m_strCachedScanCode;
    /*const*/ QString m_strCodePattern;
    QRegularExpression m_pattern;       // 编译后的正则表达式

    QString m_strdetailCodePattern;
    QRegularExpression detailPattern;

    QVBoxLayout *m_mainLayout;

    QHBoxLayout *m_btnsLayout;

    QComboBox *m_productTypeListCombo;
    QLabel *m_intervalLab1;
    QComboBox *m_yearComb;
    QComboBox *m_monthComb;
    QLabel *m_intervalLab3;
    QLabel *m_intervalLab2;
    QLineEdit *m_numberEdit;

    QLabel *m_bluetoothNameLab;

    QFrame *m_intervalLine;

    QHBoxLayout *m_operateBtnsLayout;
    QPushButton *m_okBtn;
    QTimer *m_bufferTimer;              // 缓冲区超时定时器
    ScanResult m_lastResult;

    int m_bufferTimeout = 1000;

};


#endif // SCANNERBARCODEMANAGER_H

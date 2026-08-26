#include "SystemService/ScannerBarcodeManager.h"
#include "SystemService/logutil.h"
#include "global.h"


ScannerBarcodeManager::ScannerBarcodeManager(const QString &strType, QWidget *parent)
    : QDialog(parent),
    m_strLantingType(strType),
    m_strCodePattern("[Mm][^.$]{2,5}-[A-J]{4}[0-9]{5}[Dd]")
{

    #pragma execution_character_set("utf-8");

    initUI();

    // 使用您提供的正则表达式
    m_strCodePattern = QString("[Mm]((L300)|(L310)|(L311)|(L312)|(L313)|(L314)|(L315)|(L316)|(L317)|(L318)|(L319)|(L320)|(L321)|(L322)|(L323)|(L324)|(L325)|(L326)|(L327)|(L328)|(L329)|(L330)|(L331)|(L340)|(L341)|(L342)|(L343))-[0-9]{4}[0-9]{2}[0-9]{5}[Dd]");

    // 编译正则表达式
    m_pattern = QRegularExpression(m_strCodePattern);
    // 设置匹配选项
    m_pattern.setPatternOptions(QRegularExpression::CaseInsensitiveOption);

    //m_strCachedScanCode = "ML310-20250800005D";
    //parseBarcode(m_strCachedScanCode);


#if 0
    //m_strdetailCodePattern = R"(^([Mm])(L(?:300|31[0-9]|32[0-9]|33[0-1]|34[0-3]))-(\d{4})(\d{2})(\d{5})([Dd])$)";
    setdetailPattern(R"(^([Mm])(L(?:300|31[0-9]|32[0-9]|33[0-1]|34[0-3]))-(\d{4})(\d{2})(\d{5})([Dd])$)");
#else
    QString    strdetailCodePattern = R"(^([Mm])(L(?:300|31[0-9]|32[0-9]|33[0-1]|34[0-3]))-(\d{4})(\d{2})(\d{5})([Dd])$)";
    setdetailPattern(strdetailCodePattern);
#endif

    // 初始化缓冲区定时器
    m_bufferTimer = new QTimer(this);
    m_bufferTimer->setSingleShot(true);
    connect(m_bufferTimer, &QTimer::timeout, this, &ScannerBarcodeManager::processBuffer);

    start();

}

void ScannerBarcodeManager::initUI()
{
    this->setWindowFlags(Qt::Dialog | Qt::WindowCloseButtonHint);

    this->setFocusPolicy(Qt::ClickFocus);
    this->setFocus();

    this->setWindowTitle(tr("扫码录入澜渟设备出厂编号信息"));

    this->setFixedSize(600, 400);


    m_mainLayout = new QVBoxLayout();

    m_btnsLayout = new QHBoxLayout();

    m_productTypeListCombo = new QComboBox(this);
    m_intervalLab1 = new QLabel(this);
    m_yearComb = new QComboBox(this);

    m_monthComb = new QComboBox(this);
    m_intervalLab3 = new QLabel(this);

    m_intervalLab2 = new QLabel(this);
    m_numberEdit = new QLineEdit(this);

    m_bluetoothNameLab = new QLabel(this);

    m_intervalLine = new QFrame();

    m_operateBtnsLayout = new QHBoxLayout();

    m_okBtn = new QPushButton();




    QFont hkW3Font;
    hkW3Font.setPixelSize(20);
    hkW3Font.setBold(true);

    m_mainLayout->addStretch();

    m_btnsLayout->setSpacing(0);
    m_btnsLayout->addStretch();
    QFont btNameFont;
    btNameFont.setPointSize(15);
    m_productTypeListCombo->setFont(btNameFont);
    m_productTypeListCombo->setFixedWidth(110);

    m_productTypeListCombo->setCurrentIndex(-1);
    // m_productTypeListCombo->setEnabled(false);
    m_btnsLayout->addWidget(m_productTypeListCombo);
    m_intervalLab1->setFont(btNameFont);
    m_intervalLab1->setFixedWidth(60);
    m_intervalLab1->setAlignment(Qt::AlignCenter);
    m_intervalLab1->setText("-");
    m_btnsLayout->addWidget(m_intervalLab1);
    m_yearComb->setFont(btNameFont);
    m_yearComb->setFixedWidth(100);


    m_yearComb->setCurrentIndex(-1);
    // m_yearComb->setEnabled(false);
    m_btnsLayout->addWidget(m_yearComb);

    m_intervalLab2->setFont(btNameFont);
    m_intervalLab2->setFixedWidth(60);
    m_intervalLab2->setAlignment(Qt::AlignCenter);
    m_intervalLab2->setText("-");
    m_btnsLayout->addWidget(m_intervalLab2);

    // 年份
    m_yearComb->addItem("2016", 0x10);
    m_yearComb->addItem("2017", 0x11);
    m_yearComb->addItem("2018", 0x12);
    m_yearComb->addItem("2019", 0x13);
    m_yearComb->addItem("2020", 0x14);
    m_yearComb->addItem("2021", 0x15);
    m_yearComb->addItem("2022", 0x16);
    m_yearComb->addItem("2023", 0x17);
    m_yearComb->addItem("2024", 0x18);
    m_yearComb->addItem("2025", 0x19);
    m_yearComb->addItem("2026", 0x1A);
    m_yearComb->addItem("2027", 0x1B);
    m_yearComb->addItem("2028", 0x1C);
    m_yearComb->addItem("2029", 0x1D);
    m_yearComb->addItem("2030", 0x1E);

    m_productTypeListCombo->addItem("L300", 0x60);
    m_productTypeListCombo->addItem("L310", 0x61);
    m_productTypeListCombo->addItem("L311", 0x62);
    m_productTypeListCombo->addItem("L312", 0x63);
    m_productTypeListCombo->addItem("L313", 0x64);
    m_productTypeListCombo->addItem("L314", 0x71);
    m_productTypeListCombo->addItem("L315", 0x72);
    m_productTypeListCombo->addItem("L316", 0x73);
    m_productTypeListCombo->addItem("L317", 0x74);
    m_productTypeListCombo->addItem("L318", 0x75);
    m_productTypeListCombo->addItem("L319", 0x76);
    m_productTypeListCombo->addItem("L320", 0x65);
    m_productTypeListCombo->addItem("L321", 0x66);
    m_productTypeListCombo->addItem("L322", 0x67);
    m_productTypeListCombo->addItem("L323", 0x68);
    m_productTypeListCombo->addItem("L324", 0x77);
    m_productTypeListCombo->addItem("L325", 0x78);
    m_productTypeListCombo->addItem("L326", 0x79);
    m_productTypeListCombo->addItem("L327", 0x7A);
    m_productTypeListCombo->addItem("L328", 0x7B);
    m_productTypeListCombo->addItem("L329", 0x7C);
    m_productTypeListCombo->addItem("L330", 0x69);
    m_productTypeListCombo->addItem("L331", 0x6A);
    m_productTypeListCombo->addItem("L340", 0x6D);
    m_productTypeListCombo->addItem("L341", 0x6E);
    m_productTypeListCombo->addItem("L342", 0x6F);
    m_productTypeListCombo->addItem("L343", 0x70);

    m_monthComb->addItem("01");
    m_monthComb->addItem("02");
    m_monthComb->addItem("03");
    m_monthComb->addItem("04");
    m_monthComb->addItem("05");
    m_monthComb->addItem("06");
    m_monthComb->addItem("07");
    m_monthComb->addItem("08");
    m_monthComb->addItem("09");
    m_monthComb->addItem("10");
    m_monthComb->addItem("11");
    m_monthComb->addItem("12");




    m_btnsLayout->addStretch();

    m_mainLayout->addLayout(m_btnsLayout);

    m_mainLayout->addStretch();

    btNameFont.setPointSize(26);
    btNameFont.setWeight(QFont::Bold);
    m_bluetoothNameLab->setFixedHeight(45);
    m_bluetoothNameLab->setAlignment(Qt::AlignCenter);
    m_bluetoothNameLab->setFont(btNameFont);
    m_bluetoothNameLab->setStyleSheet("QLabel{color:blue;}");
    m_mainLayout->addWidget(m_bluetoothNameLab);

    m_mainLayout->addStretch();

    m_intervalLine->setFrameShape(QFrame::HLine);
    m_intervalLine->setFrameShadow(QFrame::Sunken);

    m_mainLayout->addWidget(m_intervalLine);

    m_okBtn->setFont(hkW3Font);

    m_okBtn->setFixedSize(130, 40);
    m_okBtn->setText("确定");

    m_okBtn->setStyleSheet("QPushButton{color:blue;background-color:rgb(203,218,238)}"
                           "QPushButton:hover{color:lightblue;background-color:rgb(255,224,109)}"
                           "QPushButton:pressed{color:blue;background-color:rgb(233,108,30)}");

    m_operateBtnsLayout->addWidget(m_okBtn);

    m_mainLayout->addLayout(m_operateBtnsLayout);

    this->setLayout(m_mainLayout);



    m_monthComb->setCurrentIndex(-1);
    m_monthComb->setEnabled(false);
    m_btnsLayout->addWidget(m_monthComb);


}

void ScannerBarcodeManager::setBufferTimeout(int ms)
{
    m_bufferTimeout = qMax(10, ms);  // 最小10ms
    qDebug() << "缓冲区超时设置为:" << m_bufferTimeout << "ms";
}


void ScannerBarcodeManager::setPattern(const QString &pattern)
{
    m_strCodePattern = pattern;
    m_pattern = QRegularExpression(pattern);
    m_pattern.setPatternOptions(QRegularExpression::CaseInsensitiveOption);
    qDebug() << "扫码枪模式已更新:" << pattern;
}

void ScannerBarcodeManager::setdetailPattern(const QString &pattern)
{
    m_strdetailCodePattern.clear();
    m_strdetailCodePattern = pattern;
    detailPattern = QRegularExpression(m_strdetailCodePattern);
    detailPattern.setPatternOptions(QRegularExpression::CaseInsensitiveOption);
}

void ScannerBarcodeManager::processBuffer()
{


    QString barcode = m_strCachedScanCode.trimmed();

    // 记录原始数据
    qDebug() << "原始扫码数据:" << barcode;

    // 处理扫码数据
    parseBarcode(barcode);


    m_strCachedScanCode.clear();


}

void ScannerBarcodeManager::start()
{

    // 安装事件过滤器
    if (qApp) {
        qApp->installEventFilter(this);
    }



    qDebug() << "扫码枪管理器已启动";

}


ScannerBarcodeManager::ScanResult ScannerBarcodeManager::parseBarcode(const QString &barcode)
{
    ScanResult result;
    result.rawCode = barcode;
    result.isValid = false;

    // 使用正则表达式匹配
    QRegularExpressionMatch match = m_pattern.match(barcode);

    if (match.hasMatch()) {
        result.isValid = true;
        qDebug() << "-------- match:---------";
# if 0
        result.prefix = match.captured(0);
        result.model = match.captured(1);
        result.year = match.captured(2);
        result.monthWeek = match.captured(3);
        result.serial = match.captured(4);
        result.suffix = match.captured(5);

        qDebug() << result.prefix << result.model <<  result.year << result.monthWeek << result.serial << result.suffix;

# else
        // 提取完整匹配
        QString fullMatch = match.captured(0);

        // 使用更详细的正则表达式提取各部分
# if 0
        static QRegularExpression detailPattern(
            R"(^([Mm])(L(?:300|31[0-9]|32[0-9]|33[0-1]|34[0-3]))-(\d{4})(\d{2})(\d{5})([Dd])$)",
            QRegularExpression::CaseInsensitiveOption
            );
#endif

        QRegularExpressionMatch detailMatch = detailPattern.match(barcode);
        if (detailMatch.hasMatch()) {
            result.prefix = detailMatch.captured(1);
            result.model = detailMatch.captured(2);
            result.year = detailMatch.captured(3);
            result.monthWeek = detailMatch.captured(4);
            result.serial = detailMatch.captured(5);
            result.suffix = detailMatch.captured(6);
            qDebug() << "-------- match sucess:---------";
            qDebug() << result.prefix << result.model <<  result.year << result.monthWeek << result.serial << result.suffix;
        } else {
            // 如果详细匹配失败，尝试从完整匹配中提取
            // 简单的提取逻辑
            QStringList parts = fullMatch.split('-');
            if (parts.size() >= 2) {
                QString firstPart = parts[0];
                if (firstPart.length() >= 4) {
                    result.prefix = firstPart.left(1);
                    result.model = firstPart.mid(1);
                }

                if (parts[1].length() >= 11) {
                    result.year = parts[1].left(4);
                    result.monthWeek = parts[1].mid(4, 2);
                    result.serial = parts[1].mid(6, 5);
                    result.suffix = parts[1].right(1);
                }
            }
        }
#endif
        // 验证数据有效性
        if (!result.year.isEmpty()) {
            int year = result.year.toInt();
            if (year < 2000 || year > 2100) {
                result.isValid = false;
                qDebug() << "年份无效:" << result.year;
            }
        }

        if (!result.monthWeek.isEmpty()) {
            int monthWeek = result.monthWeek.toInt();
            if (monthWeek < 1 || monthWeek > 52) {
                result.isValid = false;
                qDebug() << "月/周无效:" << result.monthWeek;
            }
        }

        if (!result.serial.isEmpty()) {
            int serial = result.serial.toInt();
            if (serial < 0 || serial > 99999) {
                result.isValid = false;
                qDebug() << "序列号无效:" << result.serial;
            }
        }
    }else {
        qDebug() << "--------not match:---------";
    }

    return result;
}



void ScannerBarcodeManager::keyPressEvent(QKeyEvent *event)
{

    // 重置定时器
    m_bufferTimer->start(m_bufferTimeout);


      m_strCachedScanCode += event->text();
      LogInfo("[%s]",m_strCachedScanCode.toUtf8().constData());

      //QString barcode = m_strCachedScanCode.trimmed();

      // 处理特殊键
      if (event->key() == Qt::Key_Return || event->key() == Qt::Key_Enter) {
          // 回车键表示扫码结束
          //processBuffer();
          // parseBarcode(m_strCachedScanCode);
          return;
      }

}

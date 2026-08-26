#include "global.h"
#include <QFileInfo>
#include <QApplication>
#include <qDebug>

//QApplication*  qApp ;
namespace SYSCOMMONINTERFACE {

PlatFormMode_e  xPlatFormMode;
PlatFormProductType_e xPlatFormProductType;
int Uart0ConnectStatus = 0;
QString version = "V1.0.0.5";


// 定义颜色变量
QString backgroundColor = "#E3F2FD";      // 页面背景色
QString borderColor = "#90CAF9";          // 边框色（比背景深一点）
QString textColor = "#1565C0";            // 文字颜色
QString hoverColor = "rgba(144, 202, 249, 0.3)";  // 悬停色

// 设置按钮样式
QString buttonStyle = QString(
                          "QPushButton {"
                          "    background-color: %1;"           // 使用页面背景色
                          "    border: 2px solid %2;"
                          "    border-radius: 6px;"
                          "    color: %3;"
                          "    padding: 5px 10px;"
                          "    font-weight: bold;"
                          "}"
                          "QPushButton:hover {"
                          "    background-color: %2;"
                          "    border: 2px solid %2;"
                          "}"
                          "QPushButton:pressed {"
                          "    background-color: %2;"
                          "    color: white;"
                          "}"
                          ).arg(backgroundColor, borderColor, textColor, hoverColor);
// 设置QComboBox样式（完整版）
QString comboxStyle = QString(
                          "QComboBox {"
                          "    background-color: %1;"           // 背景色
                          "    border: 2px solid %2;"          // 边框色
                          "    border-radius: 6px;"            // 圆角
                          "    color: %3;"                     // 文字颜色
                          "    padding: 6px 30px 6px 12px;"    // 重要：右侧留出箭头空间
                          "    font-weight: bold;"
                          "    min-height: 16px;"              // 最小高度
                          "}"
                          "QComboBox:hover {"
                          "    background-color: %2;"
                          "    border: 2px solid %2;"
                          "}"
                          "QComboBox:on { /* 下拉时 */"
                          "    background-color: %1;"
                          "    border-bottom-left-radius: 0;"
                          "    border-bottom-right-radius: 0;"
                          "}"
                          "QComboBox::drop-down {"
                          "    subcontrol-origin: padding;"
                          "    subcontrol-position: top right;"
                          "    width: 30px;"                   // 下拉箭头宽度
                          "    border-left: 1px solid %2;"     // 箭头区域左边框
                          "    border-top-right-radius: 5px;"  // 右上角圆角
                          "    border-bottom-right-radius: 5px;" // 右下角圆角
                          "}"
                          "QComboBox::down-arrow:on { /* 下拉时箭头 */"
                          "    top: 12px;"
                          "    left: 12px;"
                          "}"
                          "QComboBox QAbstractItemView {"
                          "    background-color: white;"
                          "    border: 2px solid %2;"
                          "    border-radius: 6px;"
                          "    selection-background-color: %2;"
                          "    selection-color: white;"
                          "    outline: none;"                 // 移除焦点虚线框
                          "    min-width: 200px;"              // 下拉列表最小宽度
                          "}"
                          "QComboBox QAbstractItemView::item {"
                          "    min-height: 30px;"              // 下拉项最小高度
                          "    padding: 5px 10px;"
                          "}"
                          "QComboBox QAbstractItemView::item:hover {"
                          "    background-color: %4;"
                          "    color: %3;"
                          "}"
                          "QComboBox QAbstractItemView::item:selected {"
                          "    background-color: %2;"
                          "    color: %3;"
                          "}"
                          ).arg(backgroundColor, borderColor, textColor, hoverColor);

// 设置QLabel样式（与背景协调）
QString labelStyle = QString(
                         "QLabel {"
                         "    background-color: %1;"  // 透明背景
                         "    border: 2px solid %2;"          // 边框色
                         "    border-radius: 6px;"            // 圆角
                         "    color: %3;"                      // 文字颜色
                         "    font-weight: bold;"
                         "    font-size: 15px;"
                         "    padding: 2px;"
                         "}"
                         "QLabel:hover {"
                         "    background-color: %2;"
                         "    border: 2px solid %2;"
                         "}"
                         ).arg(backgroundColor,borderColor,textColor, hoverColor);

QString lineeditStyle = QString(
                            "QLineEdit {"
                            "    background-color: %1;"
                            "    border: 2px solid %2;"
                            "    border-radius: 6px;"
                            "    color: %3;"
                            "    padding: 3px 5px;"                         // 增加内边距
                            "    font-size: 14px;"                            // 增大字体
                            "    font-weight: 700;"
                            "    min-height: 16px;"                           // 设置最小高度
                            "    selection-background-color: %1;"
                            "    selection-color: blue;"
                            "}"
                            "QLineEdit:focus {"
                            "    border: 2px solid %3;"
                            "    background-color: %1;"
                            "    outline: none;"
                            "}"
                            "QLineEdit:hover {"
                            "    background-color: %2;"
                            "    border: 2px solid %2;"
                            "}"
                            "QLineEdit::placeholder {"
                            "    font-size: 14px;"                            // 占位符字体稍小
                            "    color: rgba(%2, 0.6);"
                            "}"
                            ).arg(backgroundColor,borderColor, textColor, hoverColor);

// QSpinBox样式
QString spinboxStyle = QString(
                           "QSpinBox {"
                           "    background-color: %1;"  // 透明背景
                           "    border: 2px solid %2;"
                           "    border-radius: 6px;"
                           "    color: %3;"
                           "    padding: 3px 5px;"
                           "    font-size: 14px;"
                           "    font-weight: 700;"
                           "    min-height: 16px;"
                           "    selection-background-color: %1;"
                           "    selection-color: blue;"
                           "}"
                           "QSpinBox:focus {"
                           "    border: 2px solid %3;"
                           "    background-color: %1;"  // 焦点时也透明
                           "    outline: none;"
                           "}"
                           "QSpinBox:hover {"
                           "    background-color: %2;"
                           "    border: 2px solid %2;"
                           "}"
                           "QSpinBox::up-button:hover, QSpinBox::down-button:hover {"
                           "    background-color: %2;"
                           "    border: 2px solid %2;"
                           "}"


                           ).arg(backgroundColor,borderColor, textColor, hoverColor);


// QDoubleSpinBox样式
QString doublespinboxStyle = QString(
                                 "QDoubleSpinBox {"
                                 "    background-color: %1;"  // 透明背景
                                 "    border: 2px solid %2;"
                                 "    border-radius: 6px;"
                                 "    color: %3;"
                                 "    padding: 3px 5px;"
                                 "    font-size: 14px;"
                                 "    font-weight: 700;"
                                 "    min-height: 16px;"
                                 "    selection-background-color: %1;"
                                 "    selection-color: blue;"
                                 "}"
                                 "QDoubleSpinBox:focus {"
                                 "    border: 2px solid %3;"
                                 "    background-color: %1;"  // 焦点时也透明
                                 "    outline: none;"
                                 "}"
                                 "QDoubleSpinBox:hover {"
                                 "    background-color: %2;"
                                 "    border: 2px solid %2;"
                                 "}"
                                 "QDoubleSpinBox::up-button:hover, QSpinBox::down-button:hover {"
                                 "    background-color: %2;"
                                 "    border: 1px solid %2;"
                                 "}"
                                 ).arg(backgroundColor,borderColor, textColor, hoverColor);


static const QString PlatFormBle_FilterName[] = {
    "MD2-L3",
    "MD2-P3",
    "MD2-E1",
    "MD2-T",
    "MDF-T",
    "MD2-H3",
    "MD2-HE",

};

const char* get_file_name(const char *filename, char *fmtfname)
{
    QFileInfo finfo(filename);

    strcpy(fmtfname, finfo.fileName().toStdString().c_str());
    return (const char*)fmtfname;
}

#if 1

QString FORMAT_MESSAGE(int msgType, const QString& msg,
                       const char* file , int line ){
    static const QString msgTypes[] = {
        "", QStringLiteral("管理工具"), QStringLiteral("调试串口"), QStringLiteral("未知")
};
char fmtfname[256] = {0};

QString processedMsg = msg.toHtmlEscaped();  // 先转义HTML特殊字符

// 只在有[]时才添加颜色
if (msg.contains('[') && msg.contains(']')) {
    QRegularExpression regex("\\[(.*?)\\]");
    processedMsg.replace(regex, "<span style='color: red;'>[\\1]</span>");
}

// 每条消息都用div包装，确保样式独立
QString formattedMsg = QStringLiteral("<div>【%1 %2】【%3 %4】 %5</div>")
                           .arg(QDateTime::currentDateTime().toString("yyyy/MM/dd hh:mm:ss"))
                           .arg(msgTypes[msgType])
                           .arg(get_file_name(file,fmtfname))
                           .arg(line)
                           .arg(processedMsg);

return formattedMsg;
}







#else


QString FORMAT_MESSAGE(int msgType, const QString& msg,
                            const char* file , int line ){
    static const QString msgTypes[] = {
        "", QStringLiteral("管理工具"), QStringLiteral("调试串口"), QStringLiteral("未知")
};
char fmtfname[256] = {0};
return QStringLiteral("【%1 %2】【%3 %4】 %5")
    .arg(QDateTime::currentDateTime().toString("yyyy/MM/dd hh:mm:ss"))
    .arg(msgTypes[msgType])
    .arg(get_file_name(file,fmtfname))
    .arg(line)
    .arg(msg);


}



#endif




int GetQLineEditIntVal(QLineEdit* pedit)
{
    bool ok;
    int Value = pedit->text().toInt(&ok);
    return Value;
}


double GetQLineEditDoubleVal(QLineEdit* pedit)
{
    bool ok;
    double Value = pedit->text().toInt(&ok);
    return Value;
}

QStringList getBleFilterNames(PlatFormProductType_e series)
{
    QStringList filterNames;

    switch (series) {

    case PlatFormProductType_L3:
        filterNames << "MD2-L3" << "MD2-P3";
    break;

    case PlatFormProductType_P3:
        filterNames << "MD2-L3" << "MD2-P3";
     break;


    case PlatFormProductType_E1:

        filterNames << "MD2-E1";
        break;

    case PlatFormProductType_T2:
       filterNames << "MD2-T" << "MDF-T" << "MD2-H3" << "MD2-HE";
    break;

    case PlatFormProductType_H3:
        filterNames << "MD2-T" << "MDF-T" << "MD2-H3" << "MD2-HE";
        break;

    case PlatFormProductType_HE2:
        filterNames << "MD2-T" << "MDF-T" << "MD2-H3" << "MD2-HE";
    break;

    case PlatFormProductType_ChargingCase:
        // charging case: host BLE scan shows all names, no filter
        break;
    case PlatFormProductType_T30PelvicHost:
        // T30 pelvic host BLE filter (optional)
        break;
    case PlatFormProductType_T30AbdomenHost:
        // T30 abdomen host BLE filter (optional)
        break;

    default:
        filterNames << "MD2-T" << "MDF-T" << "MD2-H3" << "MD2-HE"<< "MD2-L3" << "MD2-P3" << "MD2-E1";
    break;
    }

    return filterNames;
}

QString ByteArrConvStr(QByteArray data)
{
    QString out;
    out.reserve(data.size() * 3); // 预分配内存：2位十六进制+1空格
    for (quint8 b : data)
    {
        out += QString("%1 ").arg(b, 2, 16, QLatin1Char('0')).toUpper();
    }
    if (!out.isEmpty())
        out.chop(1); // 删掉末尾空格

    // 每188字符换行
    QString res;
    for (int i = 0; i < out.size(); i += 188)
    {
        int end = qMin(i + 188, out.size());
        res += out.mid(i, end - i);
        if (end != out.size())
            res += "\n";
    }
    return res;
}


QString ByteArrToAsciiStr(const QByteArray &data)
{
    QString asciiStr;

    for (int i = 0; i < data.size(); i++) {
        unsigned char ch = static_cast<unsigned char>(data[i]);

        // 可打印 ASCII 字符 (32-126)
        if (ch >= 32 && ch <= 126) {
            asciiStr.append(QChar(ch));
        }
        // 控制字符和不可打印字符用 '.' 代替
        else {
            asciiStr.append('.');
        }
    }

    return asciiStr;
}

#include <QRegularExpression>

float extractValue(const QString &data)
{
QRegularExpression re(":(\\d+)\\+([\\d\\.]+),E\\d+;");
    QRegularExpressionMatch match = re.match(data);

    if (match.hasMatch()) {
        // 提取第二个捕获组（小数点后的数字）
        QString valueStr = match.captured(2);
        return valueStr.toFloat();
    }

    return 0.0f;  // 或返回错误值
}

// 使用示例
//QString data = ":0-001.0,E000;";
//float value = extractValue(data);  // 得到 1.0


QString getVersionPart(quint8 version) {
    // 定义 BYTE10 到主版本号的映射
    static const QHash<quint8, QString> versionMap = {
        {0x01, "1.0"},
        {0x02, "2.0"},
        {0x03, "2.1"},
        {0x04, "2.2"},
        {0x05, "2.3"},
        {0x06, "2.4"}
    };
    return versionMap.value(version, "Unknown"); // 默认返回 "Unknown"
}


QString generateVersionString(quint8 verh,quint8 verm,quint8 verl) {


    // 生成版本号
    QString versionPart = getVersionPart(verh);
    return QString("%1.%2.%3")
        .arg(versionPart)   // 主版本号（如 "1.0"）
        .arg(verm)        // BYTE11 直接转十进制
        .arg(verl);       // BYTE12 直接转十进制
}


// 定义正向映射：type → 文本
QMap<quint8, QString> L3DevtypeMap = {
    {0x60, "L300"},
    {0x61, "L310"},
    {0x62, "L311"},
    {0x63, "L312"},
    {0x64, "L313"},
    {0x71, "L314"},
    {0x72, "L315"},
    {0x73, "L316"},
    {0x74, "L317"},
    {0x75, "L318"},
    {0x76, "L319"},
    {0x65, "L320"},
    {0x66, "L321"},
    {0x67, "L322"},
    {0x68, "L323"},
    {0x77, "L324"},
    {0x78, "L325"},
    {0x79, "L326"},
    {0x7A, "L327"},
    {0x7B, "L328"},
    {0x7C, "L329"},
    {0x69, "L330"},
    {0x6A, "L331"},
    {0x6D, "L340"},
    {0x6E, "L341"},
    {0x6F, "L342"},
    {0x70, "L343"},
    {0x80, "P300"},
    {0x81, "P310"},
    {0x82, "P311"},
    {0x83, "P312"},
    {0x84, "P313"},
    {0x85, "P314"},
    {0x86, "P315"},
    {0x87, "P316"},
    {0x88, "P317"},
    {0x89, "P330"},
    {0x8A, "P331"},
    {0x8B, "P332"},
    {0x8C, "P333"},
    {0x8D, "P334"},
    {0x8E, "P335"},
    {0x8F, "P336"},
    {0x90, "P337"},
    {0x91, "P338"},
    {0x92, "P339"},
    {0x93, "P350"},
    {0x94, "P351"},
    {0x95, "F110"},
    {0x96, "F111"},
    {0x97, "F112"},
    {0x98, "F113"},
    {0x99, "F130"},
    {0x9A, "F131"},
    {0x9B, "F132"},
    {0x9C, "F133"},
    {0xFF, "TYPE-ERR"},

    };

QMap<quint8, QString> T30DevtypeMap = {
    {0x30, "T30"},
    {0x31, "T31"},
    {0x32, "T32"},
    {0x33, "T33"},
    {0x34, "T34"},
    {0x35, "T35"},
    {0x36, "T36"},
    {0x37, "T37"},
    {0x39, "T39"},
    {0xFF, "TYPE-ERR"},
};

QMap<quint8, QString> L3ectypeMap = {
    {0x40, "VE300"},
    {0x41, "VE301"},
    {0x42, "VE302"},
    {0x43, "VE310"},
    {0x44, "VE311"},
    {0x45, "VE312"},
    {0x50, "RE100"},
    {0x51, "RE101"},
    {0x52, "RE102"},
    {0x53, "RE103"},
    {0x54, "RE110"},
    {0x55, "RE111"},
    {0x56, "RE112"},
    {0x57, "RE113"},
    {0xFF, "TYPE-ERR"},
};


QHash<QString, quint8> buildReverseMap(const QMap<quint8, QString> &map) {
    QHash<QString, quint8> reverseMap;
    for (auto it = map.begin(); it != map.end(); ++it) {
        reverseMap.insert(it.value(), it.key());
    }
    return reverseMap;
}


QString generateBleNameDisplayString(
    quint8 type, quint16 year, quint8 month, quint32 number, QHash< QString,quint8> &map
    ) {
    QString modelType = map.key(type, "TYPE-ERR");
    QString formattedMonth = QString("%1").arg(month, 2, 10, QLatin1Char('0'));

    // 格式：型号-type(2位) + year(4位) + month(2位) + number(原始值)
    return QString("%1-%2%3%4%5")
        .arg(modelType)                            // 型号
        .arg(type, 2, 16, QLatin1Char('0'))        // type 补零到2位
        .arg(year)                                 // 4位年份
        .arg(formattedMonth)                       // 2位月份
        .arg(number);                              // 数字直接转字符串
}

QString generatedevDisplayActiveDataString(
    quint16 year, quint8 month, quint32 day
    ) {
    QString formattedMonth = QString("%1").arg(month, 2, 10, QLatin1Char('0'));

    // 格式：型号-type(2位) + year(4位) + month(2位) + number(原始值)
    return QString("%1-%2-%3")
        .arg(year)                                 // 4位年份
        .arg(formattedMonth)                       // 2位月份
        .arg(day);                              // 数字直接转字符串
}



void updateComboBox(QComboBox *comboBox, const QString &text, const QVariant &data ) {
    int index = comboBox->findText(text); // 查找是否已存在相同文本的项

    // 如果存在，更新数据
    if (index != -1) {
        comboBox->setItemData(index, data);
    }
    // 如果不存在，追加到末尾
    else {
        comboBox->addItem(text, data);
    }
}

QStringList L30_WriteEEPComBoxStr = {

    QStringLiteral("弄好"),
    QStringLiteral("弄好1"),

};

void updateStrToComboBox(QComboBox *comboBox,QStringList& list)
{
    // 清空现有项并添加新项
    comboBox->clear();
    comboBox->addItems(list);
}


void updateStrToComboBox(QComboBox *comboBox,const QMap<quint8, QString> &map)
{
    // 清空现有项并添加新项
    comboBox->clear();
    QStringList typeNames = map.values();
    comboBox->addItems(typeNames);
}


QString getHashValue(QHash<QString,QString>* phash,QString key)
{
    QHash<QString, QString>::iterator it = phash->find(key);

    if (it != phash->end()) {
        return it.value();  // 找到key，返回值
    } else {
        return QString();  // 没找到，返回空字符串
    }
}


void setHashValue(QHash<QString,QString>* phash,QString key,QString val)
{
   phash->insert(key,val);
}


QStringList compareAndGetDifferences(int addorremv, QStringList &newList,  QStringList &curList)
{
    QStringList differences;
    // 转换为QSet便于比较
    QSet<QString> newSet = QSet<QString>::fromList(newList);
    QSet<QString> curSet = QSet<QString>::fromList(curList);

    // 找出新增的（在新列表但不在当前列表）

    if(addorremv == 0){

        QSet<QString> added = newSet - curSet;
        if (!added.isEmpty()) {

            foreach (const QString &port, added) {
                differences.append(port);
            }
        }

    } else if(addorremv == 1){

        QSet<QString> removed = curSet - newSet;
        if (!removed.isEmpty()) {

            foreach (const QString &port, removed) {
                differences.append(port);
            }
        }

    }
    curList = newList;

    return differences;
}

QString getstimerrcode(quint8 type) {
    // 定义型号映射表：type 10~15 对应 VE300~VE312
    QMap<quint8, QString> typeMap = {
                                     {0x00, QStringLiteral("电刺激参数设置成功")},
                                     {0x01,QStringLiteral("电刺激正常工作")},
                                     {0x02,QStringLiteral("低频电刺激相间间隔参数错误")},
                                     {0x03,QStringLiteral("低频电刺激频率1小于上半波脉宽+相间间隔+下半波脉宽")},
                                     {0x04,QStringLiteral("低频电刺激频率1上半波脉宽大于下半波脉宽")},
                                     {0x05,QStringLiteral("低频电刺激频率1下半波脉宽参数不合理")},
                                     {0x06,QStringLiteral("低频电刺激频率1上半波脉宽参数不合理")},
                                     {0x07,QStringLiteral("低频电刺激频率1参数不合理")},
                                     {0x08,QStringLiteral("低频电刺激频率23小于上半波脉宽+相间间隔+下半波脉宽")},
                                     {0x09,QStringLiteral("低频电刺激频率23上半波脉宽大于下半波脉宽")},
                                     {0x0A,QStringLiteral("低频电刺激频率23下半波脉宽参数不合理")},
                                     {0x0B,QStringLiteral("低频电刺激频率23上半波脉宽参数不合理")},
                                     {0x0C,QStringLiteral("低频电刺激频23率参数不合理")},
                                     {13,QStringLiteral("中频爆发占比小于最小比值")},
                                     {14,QStringLiteral("中频爆发频率超过最大值")},
                                     {15,QStringLiteral("中频爆发频率小于上半波脉宽+相间间隔+下半波脉宽")},
                                     {16,QStringLiteral("中频爆发频率上半波脉宽大于下半波脉宽")},
                                     {17,QStringLiteral("中频爆发下半波脉宽参数不合理")},
                                     {18,QStringLiteral("中频爆发上半波脉宽参数不合理")},
                                     {19,QStringLiteral("中频爆发频率不合理")},
                                     {20,QStringLiteral("中频爆发相间间隔不合理")},
                                     {21,QStringLiteral("中频调制调制深度不合理")},
                                     {22,QStringLiteral("中频调制调制占比不合理")},
                                     {23,QStringLiteral("中频调制频率不合理")},
                                     {24,QStringLiteral("中频调制频率小于上半波脉宽+相间间隔+下半波脉宽")},
                                     {25,QStringLiteral("中频调制频率上半波脉宽大于下半波脉宽")},
                                     {26,QStringLiteral("中频调制下半波脉宽参数不合理")},
                                     {27,QStringLiteral("中频调制上半波脉宽参数不合理")},
                                     {28,QStringLiteral("中频调制频率参数不合理")},
                                     {29,QStringLiteral("中频调制相间间隔不合理")},
                                     {30,QStringLiteral("电刺激上升下降时间不合理")},
                                     {31,QStringLiteral("电刺激波形极性不合理")},
                                     {32,QStringLiteral("电刺激波形交替不合理")},
                                     {33,QStringLiteral("电刺激波形类型不合理")},
                                     {34,QStringLiteral("电刺激刺激方案")},
                                     {35,QStringLiteral("电诊断频率时间小于P+N+I")},
                                     {36,QStringLiteral("电诊断频率P>N")},
                                     {37,QStringLiteral("电诊断下半波脉宽错误")},
                                     {38,QStringLiteral("电诊断上半波脉宽错误")},
                                     {39,QStringLiteral("电诊断频率错误")},
                                     {40,QStringLiteral("电诊断相间间隔错误")},

                                     };
    return typeMap.value(type, "Unknown"); // 默认返回 "Unknown" 防止无效类型
}

}

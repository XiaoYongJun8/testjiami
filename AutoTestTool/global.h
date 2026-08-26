#ifndef GLOBAL_H
#define GLOBAL_H


#include <QString>
#include <QSet>
#include <QDateTime>
#include <QLineEdit>
#include <QComboBox>
#include <QVariant>
#include <QApplication>

namespace SYSCOMMONINTERFACE {

extern QString version ;

#define  PROJECT_TEMPLATEEXCEL_FILEFOLDER_NAME   "ExcelTemplate"
#define  PROJECT_SAVEEXCEL_FILEFOLDER_NAME       "ExcelOutPut"


typedef enum{
    PlatForm_AutoTest = 0,
    PlatForm_HardWareTest

}PlatFormMode_e;


typedef enum{
    PlatFormProductType_L3 = 0,
    PlatFormProductType_P3,
    PlatFormProductType_E1,
    PlatFormProductType_T2,
    PlatFormProductType_H3,
    PlatFormProductType_HE2,
    PlatFormProductType_HD,
    PlatFormProductType_MAGGATHER,
    PlatFormProductType_ChargingCase,
    PlatFormProductType_T30PelvicHost,   /* T30盆底主机 */
    PlatFormProductType_T30AbdomenHost   /* T30腹部主机 */
}PlatFormProductType_e;


extern QString doublespinboxStyle;
extern QString spinboxStyle;
extern QString lineeditStyle;
extern QString labelStyle;
extern QString comboxStyle;
extern QString buttonStyle;

extern PlatFormMode_e  xPlatFormMode;
extern PlatFormProductType_e xPlatFormProductType;
extern int Uart0ConnectStatus;

extern QMap<quint8, QString> L3DevtypeMap;
extern QMap<quint8, QString> T30DevtypeMap;
extern QMap<quint8, QString> L3ectypeMap;
extern QHash<QString, quint8> buildReverseMap(const QMap<quint8, QString> &map);

QString FORMAT_MESSAGE(int msgType, const QString& msg,
                       const char* file , int line);

#define FormatOutputMessage(msgType, msg) FORMAT_MESSAGE(msgType, msg, __FILE__, __LINE__)

//extern QString FormatOutputMessage(int msgType, QString msg);
extern int GetQLineEditIntVal(QLineEdit* pedit);
extern double GetQLineEditDoubleVal(QLineEdit* pedit);

QStringList getBleFilterNames(PlatFormProductType_e series);
QString ByteArrConvStr(QByteArray data);
QString ByteArrToAsciiStr(const QByteArray &data);
float extractValue(const QString &data);
QString generateVersionString(quint8 verh,quint8 verm,quint8 verl);

QString generateBleNameDisplayString(
    quint8 type, quint16 year, quint8 month, quint32 number, QHash< QString,quint8> &map
    );

QString generatedevDisplayActiveDataString(
    quint16 year, quint8 month, quint32 day
    );

extern QStringList L30_WriteEEPComBoxStr;
extern void updateComboBox(QComboBox *comboBox, const QString &text, const QVariant &data = QVariant());
extern void updateStrToComboBox(QComboBox *comboBox,QStringList& list);
extern void updateStrToComboBox(QComboBox *comboBox,const QMap<quint8, QString> &map);

extern QString getHashValue(QHash<QString,QString>* phash,QString key);
extern void setHashValue(QHash<QString,QString>* phash,QString key,QString val);

extern QStringList compareAndGetDifferences(int addorremv, QStringList &newList,  QStringList &curList);

extern QString getstimerrcode(quint8 type);

}

#endif // GLOBAL_H

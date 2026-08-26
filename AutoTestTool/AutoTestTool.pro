QT       += core gui printsupport serialport network svg bluetooth axcontainer

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    MyPushButton.cpp \
    Network/AbsConnection.cpp \
    Network/AbsConnection.cpp \
    Network/AbsConnection.cpp \
    Network/AbsConnection.cpp \
    Network/AbsConnection.cpp \
    Network/CSerialPort.cpp \
    Network/CSerialPort.cpp \
    Network/CSerialPort.cpp \
    Network/CSerialPort.cpp \
    Network/CSerialPort.cpp \
    Network/CTcpClient.cpp \
    SystemService/CustomBlueTooth.cpp \
    SystemService/ProtocolParser.cpp \
    SystemService/ScannerBarCodeManager.cpp \
    SystemService/SerialPortManage.cpp \
    SystemService/hexfileparser.cpp \
    SystemService/logutil.cpp \
    SystemService/multichipbluetoothprotocol.cpp \
    SystemService/otaprocess.cpp \
    SystemService/T30EmgRawDataRecorder.cpp \
    SystemService/EmgSignalProcessor.cpp \
    SystemService/StdEmgFilter.cpp \
    SystemService/qcustomplot.cpp \
    autotestwidget.cpp \
    chargingcasetest.cpp \
    t30pelvichosttest.cpp \
    t30abdomenhosttest.cpp \
    diffproducttest.cpp \
    editconfigdialog.cpp \
    excel/exceltemplate.cpp \
    excel/execlmanger.cpp \
    global.cpp \
    logindialog.cpp \
    main.cpp \
    mainwindow.cpp

HEADERS += \
    MyPushButton.h \
    Network/AbsConnection.h \
    Network/AbsConnection.h \
    Network/AbsConnection.h \
    Network/AbsConnection.h \
    Network/AbsConnection.h \
    Network/CSerialPort.h \
    Network/CSerialPort.h \
    Network/CSerialPort.h \
    Network/CSerialPort.h \
    Network/CSerialPort.h \
    Network/CTcpClient.h \
    SystemService/CustomBlueTooth.h \
    SystemService/ProtocolParser.h \
    SystemService/ScannerBarcodeManager.h \
    SystemService/SerialPortManage.h \
    SystemService/hexfileparser.h \
    SystemService/logutil.h \
    SystemService/multichipbluetoothprotocol.h \
    SystemService/otaprocess.h \
    SystemService/EmgSignalProcessor.h \
    SystemService/StdEmgFilter.h \
    SystemService/qcustomplot.h \
    autotestwidget.h \
    chargingcasetest.h \
    t30pelvichosttest.h \
    t30abdomenhosttest.h \
    common_type.h \
    diffproducttest.h \
    editconfigdialog.h \
    excel/excelcommon.h \
    excel/exceltemplate.h \
    excel/execelmanger.h \
    global.h \
    libxl/IAutoFilterT.h \
    libxl/IBookT.h \
    libxl/IConditionalFormatT.h \
    libxl/IConditionalFormattingT.h \
    libxl/IFilterColumnT.h \
    libxl/IFontT.h \
    libxl/IFormControlT.h \
    libxl/IFormatT.h \
    libxl/IRichStringT.h \
    libxl/ISheetT.h \
    libxl/enum.h \
    libxl/libxl.h \
    libxl/setup.h \
    logindialog.h \
    lysusbcanlib/lyscan.h \
    mainwindow.h

FORMS += \
    autotestwidget.ui \
    chargingcasetest.ui \
    t30pelvichosttest.ui \
    t30abdomenhosttest.ui \
    diffproducttest.ui \
    editconfigdialog.ui \
    logindialog.ui \
    mainwindow.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    icon.qrc \
    image.qrc

DISTFILES += \
    libxl/libxl32.dll \
    libxl/libxl32.lib \
    libxl/libxl64.dll \
    libxl/libxl64.lib \
    lysusbcanlib/lyscan.dll

# RC_FILE = testtool.rc
#  RC_ICONS = appicon.ico

#RC_ICONS = hsqq.ico

RC_ICONS = LT.ico

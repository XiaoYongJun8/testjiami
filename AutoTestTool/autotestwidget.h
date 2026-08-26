#ifndef AUTOTESTWIDGET_H
#define AUTOTESTWIDGET_H

#include <QWidget>
#include <QWidget>
#include <QVector>
#include <QTimer>
#include <QMap>


#include "SystemService/qcustomplot.h"

namespace Ui {
class AutoTestWidget;
}

class AutoTestWidget : public QWidget
{
    Q_OBJECT

public:
    explicit AutoTestWidget(QWidget *parent = nullptr);
    ~AutoTestWidget();

    void paintEvent(QPaintEvent *event);

private slots:
    void solt_ResponStartAutoTestSignl();

    void on_minimumBtn_clicked();

    void on_closeBtn_clicked();

private:
    Ui::AutoTestWidget *ui;

    QString loadCfginiFilePath;

    QMap<QString, QWidget *> labelMapToTestProgress;

    QVector<QCustomPlot *> m_plotVector;
};

#endif // AUTOTESTWIDGET_H

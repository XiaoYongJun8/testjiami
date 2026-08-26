#ifndef LOGINDIALOG_H
#define LOGINDIALOG_H

#include <QDialog>

namespace Ui {
class LoginDialog;
}

class LoginDialog : public QDialog
{
    Q_OBJECT

public:
    explicit LoginDialog(QWidget *parent = nullptr);
    ~LoginDialog();

private slots:
    void on_minimumBtn_clicked();

    void on_closeBtn_clicked();

    void on_loginBtn_clicked();

signals:
    void loginCorrect();

private:
    Ui::LoginDialog *ui;
};

#endif // LOGINDIALOG_H

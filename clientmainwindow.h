#ifndef CLIENTMAINWINDOW_H
#define CLIENTMAINWINDOW_H


#include <QMainWindow>
#include <QSqlDatabase>
#include <QDebug>
#include <QSqlQuery>
#include <QMessageBox>
#include <QCryptographicHash>   //用于密码加密
#include <QSqlError>
QT_BEGIN_NAMESPACE
namespace Ui { class ClientMainWindow; }
QT_END_NAMESPACE

class ClientMainWindow : public QMainWindow
{
    Q_OBJECT

public:
    ClientMainWindow(QWidget *parent = nullptr);
    ~ClientMainWindow();


private:
    bool createUserTable(); //创建用户表
    QString encryptPassword(const QString &password);  // 密码加密


private slots:
    void on_login_btn_clicked();

    void on_register_btn_clicked();

private:
    Ui::ClientMainWindow *ui;
    QString username;
    QString password;

};
#endif // CLIENTMAINWINDOW_H
